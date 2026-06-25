#include <8052.h>

/*
 * task01: 跑马灯 + 蜂鸣器音乐 + 外部中断按键控制
 *
 * 默认硬件连接（可按实际开发板调整端口宏）：
 *   D1~D8 LED&交通灯模块 : P20~P27，低电平点亮
 *   蜂鸣器模块           : P15 -> J7，方波驱动
 *   独立按键 K3/INT0     : P32 -> K3，下降沿触发外部中断0
 */

#define FOSC_HZ 11059200UL
#define TIMER_CLOCK_HZ (FOSC_HZ / 12UL)
#define TIMER0_RELOAD (65536UL - (TIMER_CLOCK_HZ / 1000UL))
#define TIMER0_RELOAD_H ((unsigned char)(TIMER0_RELOAD >> 8))
#define TIMER0_RELOAD_L ((unsigned char)(TIMER0_RELOAD & 0xffU))

#define LED_PORT P2
#define LED_ACTIVE_LOW 1

#define NOTE_REST 0U
#define NOTE_C4 262U
#define NOTE_D4 294U
#define NOTE_E4 330U
#define NOTE_F4 349U
#define NOTE_G4 392U
#define NOTE_A4 440U
#define NOTE_B4 494U
#define NOTE_C5 523U

#define MODE_FORWARD 0U
#define MODE_REVERSE 1U
#define MODE_PINGPONG 2U
#define MODE_PAUSE 3U
#define MODE_COUNT 4U

#define KEY_DEBOUNCE_MS 60U

typedef unsigned char u8;
typedef unsigned int u16;

typedef struct {
  u16 freq_hz;
  u16 duration_ms;
} note_t;

__sbit __at(0x95) BUZZER;   /* P1.5 */
__sbit __at(0xb2) KEY_INT0; /* P3.2 / INT0 */

static const note_t melody[] = {
    {NOTE_C4, 350}, {NOTE_C4, 350}, {NOTE_G4, 350}, {NOTE_G4, 350},
    {NOTE_A4, 350}, {NOTE_A4, 350}, {NOTE_G4, 700}, {NOTE_REST, 120},
    {NOTE_F4, 350}, {NOTE_F4, 350}, {NOTE_E4, 350}, {NOTE_E4, 350},
    {NOTE_D4, 350}, {NOTE_D4, 350}, {NOTE_C4, 700}, {NOTE_REST, 180},
    {NOTE_G4, 350}, {NOTE_G4, 350}, {NOTE_F4, 350}, {NOTE_F4, 350},
    {NOTE_E4, 350}, {NOTE_E4, 350}, {NOTE_D4, 700}, {NOTE_REST, 120},
    {NOTE_G4, 350}, {NOTE_G4, 350}, {NOTE_F4, 350}, {NOTE_F4, 350},
    {NOTE_E4, 350}, {NOTE_E4, 350}, {NOTE_D4, 700}, {NOTE_REST, 180},
    {NOTE_C4, 350}, {NOTE_C4, 350}, {NOTE_G4, 350}, {NOTE_G4, 350},
    {NOTE_A4, 350}, {NOTE_A4, 350}, {NOTE_G4, 700}, {NOTE_REST, 120},
    {NOTE_F4, 350}, {NOTE_F4, 350}, {NOTE_E4, 350}, {NOTE_E4, 350},
    {NOTE_D4, 350}, {NOTE_D4, 350}, {NOTE_C4, 900}, {NOTE_REST, 250},
};

#define MELODY_LENGTH ((u8)(sizeof(melody) / sizeof(melody[0])))

static volatile u8 control_mode = MODE_FORWARD;
static volatile u8 mode_changed = 0;
static volatile u8 led_step_requested = 0;
static volatile u8 note_finished = 0;
static volatile u8 music_enabled = 1;

static volatile u16 led_elapsed_ms = 0;
static volatile u16 led_period_ms = 160;
static volatile u16 note_remaining_ms = 1;
static volatile u16 key_lock_ms = 0;
static volatile u16 timer1_reload = 0;

static u8 led_index = 0;
static signed char led_direction = 1;
static u8 pause_blink = 0;
static u8 note_index = 0;

static void set_led_mask(u8 mask) {
#if LED_ACTIVE_LOW
  LED_PORT = (u8)(~mask);
#else
  LED_PORT = mask;
#endif
}

static void load_timer1(u16 reload_value) {
  TH1 = (u8)(reload_value >> 8);
  TL1 = (u8)(reload_value & 0xffU);
}

static void stop_tone(void) {
  TR1 = 0;
  ET1 = 0;
  BUZZER = 1;
}

static void start_tone(u16 freq_hz) {
  unsigned long half_period_counts;
  u16 reload_value;

  if ((freq_hz == NOTE_REST) || (music_enabled == 0)) {
    stop_tone();
    return;
  }

  half_period_counts = TIMER_CLOCK_HZ / ((unsigned long)freq_hz * 2UL);
  if (half_period_counts == 0UL) {
    half_period_counts = 1UL;
  }
  if (half_period_counts > 65535UL) {
    half_period_counts = 65535UL;
  }

  reload_value = (u16)(65536UL - half_period_counts);

  TR1 = 0;
  ET1 = 0;
  timer1_reload = reload_value;
  load_timer1(reload_value);
  TF1 = 0;
  ET1 = 1;
  TR1 = 1;
}

static void play_current_note(void) {
  u16 duration;
  u16 freq;

  freq = melody[note_index].freq_hz;
  duration = melody[note_index].duration_ms;

  ET0 = 0;
  note_remaining_ms = duration;
  note_finished = 0;
  ET0 = 1;

  start_tone(freq);
}

static void play_next_note(void) {
  ++note_index;
  if (note_index >= MELODY_LENGTH) {
    note_index = 0;
  }
  play_current_note();
}

static void set_led_period(u16 period_ms) {
  ET0 = 0;
  led_period_ms = period_ms;
  led_elapsed_ms = 0;
  led_step_requested = 1;
  ET0 = 1;
}

static void apply_mode(void) {
  switch (control_mode) {
  case MODE_FORWARD:
    music_enabled = 1;
    led_direction = 1;
    set_led_period(160);
    play_current_note();
    break;

  case MODE_REVERSE:
    music_enabled = 1;
    led_direction = -1;
    set_led_period(160);
    play_current_note();
    break;

  case MODE_PINGPONG:
    music_enabled = 1;
    led_direction = 1;
    set_led_period(85);
    play_current_note();
    break;

  default:
    music_enabled = 0;
    stop_tone();
    set_led_period(250);
    break;
  }
}

static void update_led_pattern(void) {
  switch (control_mode) {
  case MODE_FORWARD:
    led_index = (u8)((led_index + 1U) & 0x07U);
    set_led_mask((u8)(1U << led_index));
    break;

  case MODE_REVERSE:
    led_index = (led_index == 0U) ? 7U : (u8)(led_index - 1U);
    set_led_mask((u8)(1U << led_index));
    break;

  case MODE_PINGPONG:
    if (led_index == 0U) {
      led_direction = 1;
    } else if (led_index == 7U) {
      led_direction = -1;
    }
    led_index = (u8)((signed char)led_index + led_direction);
    set_led_mask((u8)(1U << led_index));
    break;

  default:
    pause_blink = (u8)!pause_blink;
    set_led_mask(pause_blink ? 0xffU : 0x00U);
    break;
  }
}

static void timer0_init(void) {
  TMOD &= 0xf0U;
  TMOD |= 0x01U; /* Timer0, mode 1: 16 bit */
  TH0 = TIMER0_RELOAD_H;
  TL0 = TIMER0_RELOAD_L;
  TF0 = 0;
  ET0 = 1;
  TR0 = 1;
}

static void timer1_init(void) {
  TMOD &= 0x0fU;
  TMOD |= 0x10U; /* Timer1, mode 1: 16 bit */
  TF1 = 0;
  ET1 = 0;
  TR1 = 0;
}

static void int0_init(void) {
  KEY_INT0 = 1; /* 释放 P3.2，使其作为输入并由按键拉低 */
  IT0 = 1;      /* 下降沿触发 */
  EX0 = 1;
}

void timer0_isr(void) __interrupt(1) {
  TH0 = TIMER0_RELOAD_H;
  TL0 = TIMER0_RELOAD_L;

  if (key_lock_ms > 0U) {
    --key_lock_ms;
  }

  ++led_elapsed_ms;
  if (led_elapsed_ms >= led_period_ms) {
    led_elapsed_ms = 0;
    led_step_requested = 1;
  }

  if (music_enabled != 0U) {
    if (note_remaining_ms > 0U) {
      --note_remaining_ms;
      if (note_remaining_ms == 0U) {
        note_finished = 1;
      }
    }
  }
}

void timer1_isr(void) __interrupt(3) {
  load_timer1(timer1_reload);
  if (music_enabled != 0U) {
    BUZZER = !BUZZER;
  } else {
    BUZZER = 1;
  }
}

void int0_isr(void) __interrupt(0) {
  if ((key_lock_ms == 0U) && (KEY_INT0 == 0)) {
    key_lock_ms = KEY_DEBOUNCE_MS;
    ++control_mode;
    if (control_mode >= MODE_COUNT) {
      control_mode = MODE_FORWARD;
    }
    mode_changed = 1;
  }
}

void main(void) {
  LED_PORT = 0xffU;
  BUZZER = 1;

  timer0_init();
  timer1_init();
  int0_init();
  EA = 1;

  set_led_mask(0x01U);
  play_current_note();

  while (1) {
    if (mode_changed != 0U) {
      mode_changed = 0;
      apply_mode();
    }

    if (led_step_requested != 0U) {
      led_step_requested = 0;
      update_led_pattern();
    }

    if (note_finished != 0U) {
      note_finished = 0;
      if (music_enabled != 0U) {
        play_next_note();
      }
    }
  }
}
