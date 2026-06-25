#include <8052.h>

#define FOSC_HZ 11059200UL
#define DELAY_CYCLES_PER_MS (FOSC_HZ / 12000UL)

static void delay_ms(unsigned int ms) {
  unsigned int i;

  while (ms--) {
    for (i = 0; i < DELAY_CYCLES_PER_MS; ++i) {
      __asm nop __endasm;
    }
  }
}

void main(void) {
  while (1) {
    P1 ^= 0x01;
    delay_ms(500);
  }
}

int add(int a, int b) { return a + b; }
