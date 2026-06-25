#include <8052.h>

#define FOSC_HZ 11059200UL
#define TIMER0_RELOAD (65536UL - (FOSC_HZ / 12UL / 1000UL))
#define TIMER0_TH ((unsigned char)(TIMER0_RELOAD >> 8))
#define TIMER0_TL ((unsigned char)(TIMER0_RELOAD & 0xff))
#define RX_BUF_SIZE 8
#define RX_BUF_MASK (RX_BUF_SIZE - 1)

/*
 * Task 03 综合系统（SDCC / 8051）
 * 硬件建议：
 * - LCD1602 4 位模式：P0.4~P0.7 -> D4~D7，P2.5 -> RW，P2.6 -> RS，P2.7 -> E
 * - 4x4 矩阵键盘：P1.0~P1.7 -> JP3
 * - 74HC595 跑马灯：P3.4 -> SER，P3.5 -> RCLK，P3.6 -> SRCLK，Q0~Q7 -> 8 个 LED
 * - 蜂鸣器：P3.7
 * - 外部中断按键：P3.2 / INT0，低电平下降沿触发
 * - 串口：P3.0/RXD、P3.1/TXD，9600 8N1（11.0592 MHz）
 */

typedef unsigned char u8;
typedef unsigned int u16;

__sbit __at (0xA5) LCD_RW;
__sbit __at (0xA6) LCD_RS;
__sbit __at (0xA7) LCD_E;

__sbit __at (0xB2) INT0_KEY;
__sbit __at (0xB4) HC595_SER;
__sbit __at (0xB5) HC595_RCLK;
__sbit __at (0xB6) HC595_SRCLK;
__sbit __at (0xB7) BUZZER;

static volatile u16 g_ms;
static volatile u8 g_led_step_flag;
static volatile u8 g_ui_dirty;
static volatile u8 g_rx_buf[RX_BUF_SIZE];
static volatile u8 g_rx_head;
static volatile u8 g_rx_tail;
static volatile u8 g_rx_overflow;
static volatile u16 g_beep_ms;
static volatile u8 g_beep_divider;
static volatile u16 g_led_elapsed;

static u8 g_run_enable = 1;
static u8 g_led_pattern = 0xfe;
static u8 g_led_reverse;
static u8 g_speed_index = 2;
static u8 g_last_key = 0xff;
static u8 g_last_rx = '-';
static u16 g_last_int0_ms;

static const u16 g_speed_table[5] = {800, 400, 200, 120, 60};

static void delay_cycles(u16 cycles) {
  while (cycles--) {
    __asm nop __endasm;
  }
}

static void delay_ms(u16 ms) {
  u16 i;

  while (ms--) {
    for (i = 0; i < (u16)(FOSC_HZ / 12000UL); ++i) {
      __asm nop __endasm;
    }
  }
}

static char hex_to_char(u8 value) {
  value &= 0x0f;
  if (value < 10) {
    return (char)('0' + value);
  }
  return (char)('A' + value - 10);
}

static u8 char_to_hex(u8 value) {
  if (value >= '0' && value <= '9') {
    return (u8)(value - '0');
  }
  if (value >= 'A' && value <= 'F') {
    return (u8)(value - 'A' + 10);
  }
  if (value >= 'a' && value <= 'f') {
    return (u8)(value - 'a' + 10);
  }
  return 0xff;
}

static u8 printable_char(u8 value) {
  if (value >= 32 && value <= 126) {
    return value;
  }
  return '?';
}

static u8 rotate_left8(u8 value) {
  return (u8)((value << 1) | (value >> 7));
}

static u8 rotate_right8(u8 value) {
  return (u8)((value >> 1) | (value << 7));
}

static void request_beep(u16 ms) {
  g_beep_ms = ms;
  g_beep_divider = 0;
  g_ui_dirty = 1;
}

static void hc595_write(u8 value) {
  u8 i;

  for (i = 0; i < 8; ++i) {
    HC595_SER = (value & 0x80) ? 1 : 0;
    value <<= 1;
    HC595_SRCLK = 0;
    delay_cycles(2);
    HC595_SRCLK = 1;
  }

  HC595_RCLK = 0;
  delay_cycles(2);
  HC595_RCLK = 1;
}

static void running_light_refresh(void) {
  if (g_run_enable) {
    hc595_write(g_led_pattern);
  } else {
    hc595_write(0xff);
  }
}

static void running_light_step(void) {
  if (!g_run_enable) {
    running_light_refresh();
    return;
  }

  if (g_led_reverse) {
    g_led_pattern = rotate_right8(g_led_pattern);
  } else {
    g_led_pattern = rotate_left8(g_led_pattern);
  }
  running_light_refresh();
}

static void lcd_pulse_enable(void) {
  LCD_E = 1;
  delay_cycles(20);
  LCD_E = 0;
}

static void lcd_write4(u8 value) {
  P0 = (u8)((P0 & 0x0f) | (value & 0xf0));
  lcd_pulse_enable();
}

static void lcd_write_byte(u8 value, u8 is_data) {
  LCD_RS = is_data ? 1 : 0;
  LCD_RW = 0;
  lcd_write4(value);
  lcd_write4((u8)(value << 4));
  delay_ms(2);
}

static void lcd_cmd(u8 command) {
  lcd_write_byte(command, 0);
}

static void lcd_data(u8 data_value) {
  lcd_write_byte(data_value, 1);
}

static void lcd_goto(u8 row, u8 col) {
  lcd_cmd((u8)((row ? 0xc0 : 0x80) + col));
}

static void lcd_puts(const char *text) {
  while (*text) {
    lcd_data((u8)*text++);
  }
}

static void lcd_fill_spaces(u8 count) {
  while (count--) {
    lcd_data(' ');
  }
}

static void lcd_init(void) {
  LCD_RS = 0;
  LCD_RW = 0;
  LCD_E = 0;
  delay_ms(20);

  lcd_write4(0x30);
  delay_ms(5);
  lcd_write4(0x30);
  delay_ms(5);
  lcd_write4(0x30);
  delay_ms(1);
  lcd_write4(0x20);
  delay_ms(1);

  lcd_cmd(0x28);
  lcd_cmd(0x0c);
  lcd_cmd(0x06);
  lcd_cmd(0x01);
}

static void lcd_show_status(void) {
  char key_char;
  char dir_char;
  char beep_char;

  key_char = (g_last_key == 0xff) ? '-' : hex_to_char(g_last_key);
  dir_char = g_led_reverse ? '<' : '>';
  beep_char = g_beep_ms ? '1' : '0';

  lcd_goto(0, 0);
  lcd_puts("K:");
  lcd_data((u8)key_char);
  lcd_puts(" R:");
  lcd_data(printable_char(g_last_rx));
  lcd_puts(" RUN:");
  lcd_data(g_run_enable ? '1' : '0');
  lcd_fill_spaces(3);

  lcd_goto(1, 0);
  lcd_puts("SPD:");
  lcd_data((u8)('1' + g_speed_index));
  lcd_puts(" DIR:");
  lcd_data((u8)dir_char);
  lcd_puts(" B:");
  lcd_data((u8)beep_char);
  lcd_data(' ');
}

static void uart_init(void) {
  SCON = 0x50;
  TMOD = (u8)((TMOD & 0x0f) | 0x20);
  PCON &= 0x7f;
  TH1 = 0xfd;
  TL1 = 0xfd;
  TR1 = 1;
  ES = 1;
}

static void uart_send_char(u8 value) {
  ES = 0;
  TI = 0;
  SBUF = value;
  while (!TI) {
  }
  TI = 0;
  ES = 1;
}

static void uart_send_string(const char *text) {
  while (*text) {
    uart_send_char((u8)*text++);
  }
}

static void uart_send_hex_line(const char *prefix, u8 value) {
  uart_send_string(prefix);
  uart_send_char((u8)hex_to_char(value));
  uart_send_string("\r\n");
}

static u8 uart_get_char(u8 *value) {
  u8 result = 0;

  ES = 0;
  if (g_rx_tail != g_rx_head) {
    *value = g_rx_buf[g_rx_tail];
    g_rx_tail = (u8)((g_rx_tail + 1) & RX_BUF_MASK);
    result = 1;
  }
  ES = 1;
  return result;
}

static void speed_up(void) {
  if (g_speed_index < 4) {
    ++g_speed_index;
  }
  g_ui_dirty = 1;
}

static void speed_down(void) {
  if (g_speed_index > 0) {
    --g_speed_index;
  }
  g_ui_dirty = 1;
}

static void apply_control(u8 command, u8 from_uart) {
  u8 hex_value;

  hex_value = char_to_hex(command);
  if (hex_value != 0xff) {
    if (from_uart) {
      g_last_rx = command;
    } else {
      g_last_key = hex_value;
    }
  } else if (from_uart) {
    g_last_rx = command;
  }

  switch (command) {
  case '0':
    g_run_enable = 0;
    running_light_refresh();
    break;
  case '1':
    g_run_enable = 1;
    running_light_refresh();
    break;
  case '2':
  case '+':
    speed_up();
    break;
  case '3':
  case '-':
    speed_down();
    break;
  case '4':
  case 'R':
  case 'r':
    g_led_reverse = !g_led_reverse;
    break;
  case '5':
    request_beep(120);
    break;
  case 'B':
  case 'b':
    if (from_uart) {
      request_beep(120);
    }
    break;
  default:
    break;
  }

  g_ui_dirty = 1;
}

static void handle_key(u8 key_value) {
  char command;

  command = hex_to_char(key_value);
  apply_control((u8)command, 0);
  request_beep(60);
  uart_send_hex_line("KEY=", key_value);
}

static void handle_uart_char(u8 value) {
  if (value == '\r' || value == '\n') {
    return;
  }

  apply_control(value, 1);
  request_beep(40);
  uart_send_string("RX=");
  uart_send_char(printable_char(value));
  uart_send_string("\r\n");
}

static u8 keypad_scan(void) {
  u8 col_value;
  u8 row_value;
  u8 base;
  u8 key = 0xff;
  u8 wait_count = 0;

  P1 = 0x0f;
  if (P1 == 0x0f) {
    return 0xff;
  }

  delay_ms(10);
  P1 = 0x0f;
  if (P1 == 0x0f) {
    return 0xff;
  }

  col_value = (u8)(P1 & 0x0f);
  switch (col_value) {
  case 0x07:
    base = 0;
    break;
  case 0x0b:
    base = 1;
    break;
  case 0x0d:
    base = 2;
    break;
  case 0x0e:
    base = 3;
    break;
  default:
    return 0xff;
  }

  P1 = 0xf0;
  row_value = (u8)(P1 & 0xf0);
  switch (row_value) {
  case 0x70:
    key = base;
    break;
  case 0xb0:
    key = (u8)(base + 4);
    break;
  case 0xd0:
    key = (u8)(base + 8);
    break;
  case 0xe0:
    key = (u8)(base + 12);
    break;
  default:
    key = 0xff;
    break;
  }

  while (wait_count < 80) {
    P1 = 0x0f;
    if (P1 == 0x0f) {
      break;
    }
    delay_ms(2);
    ++wait_count;
  }

  return key;
}

static void timer0_init(void) {
  TMOD = (u8)((TMOD & 0xf0) | 0x01);
  TH0 = TIMER0_TH;
  TL0 = TIMER0_TL;
  ET0 = 1;
  TR0 = 1;
}

static void int0_init(void) {
  INT0_KEY = 1;
  IT0 = 1;
  EX0 = 1;
}

static void system_init(void) {
  BUZZER = 1;
  HC595_SER = 0;
  HC595_SRCLK = 1;
  HC595_RCLK = 1;
  P1 = 0xff;

  lcd_init();
  uart_init();
  timer0_init();
  int0_init();
  EA = 1;

  running_light_refresh();
  lcd_show_status();
  uart_send_string("Task03 ready: keypad 0-F, UART 0/1 +/- R B\r\n");
}

void timer0_isr(void) __interrupt(1) {
  TH0 = TIMER0_TH;
  TL0 = TIMER0_TL;

  ++g_ms;

  if (g_beep_ms) {
    --g_beep_ms;
    ++g_beep_divider;
    if (g_beep_divider >= 1) {
      g_beep_divider = 0;
      BUZZER = !BUZZER;
    }
    if (!g_beep_ms) {
      BUZZER = 1;
      g_ui_dirty = 1;
    }
  }

  ++g_led_elapsed;
  if (g_led_elapsed >= g_speed_table[g_speed_index]) {
    g_led_elapsed = 0;
    g_led_step_flag = 1;
  }
}

void int0_isr(void) __interrupt(0) {
  u16 now = g_ms;

  if ((u16)(now - g_last_int0_ms) > 50) {
    g_last_int0_ms = now;
    g_run_enable = !g_run_enable;
    request_beep(80);
    g_ui_dirty = 1;
  }
}

void serial_isr(void) __interrupt(4) {
  u8 value;
  u8 next_head;

  if (RI) {
    RI = 0;
    value = SBUF;
    next_head = (u8)((g_rx_head + 1) & RX_BUF_MASK);
    if (next_head != g_rx_tail) {
      g_rx_buf[g_rx_head] = value;
      g_rx_head = next_head;
    } else {
      g_rx_overflow = 1;
    }
  }

  if (TI) {
    TI = 0;
  }
}

void main(void) {
  u8 key_value;
  u8 rx_value;

  system_init();

  while (1) {
    key_value = keypad_scan();
    if (key_value != 0xff) {
      handle_key(key_value);
    }

    while (uart_get_char(&rx_value)) {
      handle_uart_char(rx_value);
    }

    if (g_rx_overflow) {
      g_rx_overflow = 0;
      uart_send_string("RX overflow\r\n");
    }

    if (g_led_step_flag) {
      g_led_step_flag = 0;
      running_light_step();
    }

    if (g_ui_dirty) {
      g_ui_dirty = 0;
      lcd_show_status();
    }
  }
}
