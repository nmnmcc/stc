#include <8052.h>

/*
 * Task 02: UART + 4x4 matrix keyboard + 8-digit 7-segment display.
 * Target: 8051/STC, SDCC syntax, 11.0592 MHz crystal.
 *
 * Hardware mapping follows the Puzhong/51 examples in docs/experiments:
 * - Dynamic 7-segment segment bus: P0 -> J6/J22
 * - 74HC138 digit select: P2.2/P2.3/P2.4 -> J9 A/B/C
 * - 4x4 matrix keyboard: P1 -> JP3/J20
 * - UART: P3.0 RXD, P3.1 TXD, 9600 8N1
 */

typedef unsigned char u8;
typedef unsigned int u16;

#define GPIO_DIG P0
#define GPIO_KEY P1

#define DISPLAY_DIGITS 8
#define NO_KEY 0xFF
#define RX_BUF_SIZE 16

__sbit __at(0xA2) SEG_LSA; /* P2.2 */
__sbit __at(0xA3) SEG_LSB; /* P2.3 */
__sbit __at(0xA4) SEG_LSC; /* P2.4 */

static volatile u8 rx_buf[RX_BUF_SIZE];
static volatile u8 rx_head;
static volatile u8 rx_tail;
static volatile u8 rx_overflow;

static u8 display_chars[DISPLAY_DIGITS] = {' ', ' ', ' ', ' ', ' ', ' ', '0', '2'};
static u8 display_pos;
static u8 key_locked;

static void delay_ticks(u16 ticks) {
  while (ticks--) {
    __asm nop __endasm;
  }
}

static void delay_1ms(void) {
  u16 i;

  for (i = 0; i < 110; ++i) {
    __asm nop __endasm;
  }
}

static u8 char_to_seg(u8 ch) {
  switch (ch) {
  case '0':
  case 'O':
    return 0x3F;
  case '1':
  case 'I':
    return 0x06;
  case '2':
    return 0x5B;
  case '3':
    return 0x4F;
  case '4':
    return 0x66;
  case '5':
  case 'S':
  case 's':
    return 0x6D;
  case '6':
    return 0x7D;
  case '7':
    return 0x07;
  case '8':
    return 0x7F;
  case '9':
    return 0x6F;
  case 'A':
  case 'a':
    return 0x77;
  case 'B':
  case 'b':
    return 0x7C;
  case 'C':
  case 'c':
    return 0x39;
  case 'D':
  case 'd':
    return 0x5E;
  case 'E':
  case 'e':
    return 0x79;
  case 'F':
  case 'f':
    return 0x71;
  case 'H':
  case 'h':
    return 0x76;
  case 'L':
  case 'l':
    return 0x38;
  case 'P':
  case 'p':
    return 0x73;
  case 'R':
  case 'r':
    return 0x50;
  case 'T':
  case 't':
    return 0x78;
  case 'U':
  case 'u':
    return 0x3E;
  case '-':
    return 0x40;
  case '_':
    return 0x08;
  case ' ':
    return 0x00;
  default:
    return 0x40; /* unsupported ASCII is shown as '-' */
  }
}

static void display_clear(void) {
  u8 i;

  for (i = 0; i < DISPLAY_DIGITS; ++i) {
    display_chars[i] = ' ';
  }
}

static void display_shift_in(u8 ch) {
  u8 i;

  for (i = 0; i < DISPLAY_DIGITS - 1; ++i) {
    display_chars[i] = display_chars[i + 1];
  }
  display_chars[DISPLAY_DIGITS - 1] = ch;
}

static void display_backspace(void) {
  u8 i;

  for (i = DISPLAY_DIGITS - 1; i > 0; --i) {
    display_chars[i] = display_chars[i - 1];
  }
  display_chars[0] = ' ';
}

static void display_select_digit(u8 pos) {
  SEG_LSA = pos & 0x01;
  SEG_LSB = (pos >> 1) & 0x01;
  SEG_LSC = (pos >> 2) & 0x01;
}

static void display_refresh_one(void) {
  GPIO_DIG = 0x00;
  display_select_digit(display_pos);
  GPIO_DIG = char_to_seg(display_chars[display_pos]);
  delay_1ms();
  GPIO_DIG = 0x00;

  ++display_pos;
  if (display_pos >= DISPLAY_DIGITS) {
    display_pos = 0;
  }
}

static void display_refresh_many(u8 count) {
  while (count--) {
    display_refresh_one();
  }
}

static void uart_init(void) {
  SCON = 0x50;              /* mode 1, 8-bit UART, REN=1 */
  TMOD = (TMOD & 0x0F) | 0x20; /* Timer1 mode 2 auto reload */
  PCON &= 0x7F;             /* SMOD=0 */
  TH1 = 0xFD;               /* 9600 baud @ 11.0592 MHz */
  TL1 = 0xFD;
  TR1 = 1;
  ES = 1;
  EA = 1;
}

static void uart_putc(u8 ch) {
  ES = 0;
  TI = 0;
  SBUF = ch;
  while (!TI) {
    ;
  }
  TI = 0;
  ES = 1;
}

static void uart_puts(const char *s) {
  while (*s) {
    uart_putc((u8)*s++);
  }
}

static u8 uart_getc(u8 *ch) {
  u8 ok;

  ok = 0;
  ES = 0;
  if (rx_tail != rx_head) {
    *ch = rx_buf[rx_tail];
    rx_tail = (rx_tail + 1) & (RX_BUF_SIZE - 1);
    ok = 1;
  }
  ES = 1;

  return ok;
}

static u8 key_read_raw(void) {
  u8 col;
  u8 row;
  u8 value;

  value = NO_KEY;
  GPIO_KEY = 0x0F;
  delay_ticks(8);
  if ((GPIO_KEY & 0x0F) == 0x0F) {
    return NO_KEY;
  }

  switch (GPIO_KEY & 0x0F) {
  case 0x07:
    col = 0;
    break;
  case 0x0B:
    col = 1;
    break;
  case 0x0D:
    col = 2;
    break;
  case 0x0E:
    col = 3;
    break;
  default:
    return NO_KEY;
  }

  GPIO_KEY = 0xF0;
  delay_ticks(8);
  switch (GPIO_KEY & 0xF0) {
  case 0x70:
    row = 0;
    break;
  case 0xB0:
    row = 1;
    break;
  case 0xD0:
    row = 2;
    break;
  case 0xE0:
    row = 3;
    break;
  default:
    return NO_KEY;
  }

  value = (row << 2) + col;
  return value;
}

static u8 key_scan_event(void) {
  u8 first;
  u8 second;

  first = key_read_raw();
  if (key_locked) {
    if (first == NO_KEY) {
      key_locked = 0;
    }
    return NO_KEY;
  }

  if (first == NO_KEY) {
    return NO_KEY;
  }

  display_refresh_many(20); /* debounce while keeping the display alive */
  second = key_read_raw();
  if (second == first) {
    key_locked = 1;
    return second;
  }

  return NO_KEY;
}

static u8 key_to_hex_char(u8 key) {
  if (key < 10) {
    return (u8)('0' + key);
  }
  return (u8)('A' + key - 10);
}

static void handle_key(u8 key) {
  u8 ch;

  if (key > 15) {
    return;
  }

  ch = key_to_hex_char(key);
  display_shift_in(ch);
  uart_puts("K:");
  uart_putc(ch);
  uart_puts("\r\n");
}

static void handle_uart_char(u8 ch) {
  if ((ch == '\r') || (ch == '\n')) {
    return;
  }

  if (ch == '!') {
    display_clear();
    uart_puts("CLR\r\n");
    return;
  }

  if ((ch == 0x08) || (ch == 0x7F)) {
    display_backspace();
    uart_puts("BS\r\n");
    return;
  }

  display_shift_in(ch);
  uart_putc(ch); /* echo PC input */
}

void serial_isr(void) __interrupt(4) {
  u8 next;

  if (RI) {
    RI = 0;
    next = (rx_head + 1) & (RX_BUF_SIZE - 1);
    if (next != rx_tail) {
      rx_buf[rx_head] = SBUF;
      rx_head = next;
    } else {
      rx_overflow = 1;
    }
  }

  if (TI) {
    TI = 0;
  }
}

void main(void) {
  u8 ch;
  u8 key;

  GPIO_DIG = 0x00;
  GPIO_KEY = 0x0F;
  uart_init();
  uart_puts("Task02 ready: UART+KEY+7SEG 9600. Send chars, ! clear.\r\n");

  while (1) {
    display_refresh_one();

    if (uart_getc(&ch)) {
      handle_uart_char(ch);
    }

    if (rx_overflow) {
      rx_overflow = 0;
      uart_puts("\r\nRX overflow\r\n");
    }

    key = key_scan_event();
    if (key != NO_KEY) {
      handle_key(key);
    }
  }
}
