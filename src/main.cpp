#include "driverlib/cs.h"
#include "driverlib/flash.h"
#include "driverlib/gpio.h"
#include "driverlib/pcm.h"
#include "driverlib/rom_map.h"
#include "zephyr/kernel.h"
#include <cstdint>
#include <key.hpp>
#include <led.hpp>

static inline void SysInit() {
  WDTCTL = WDTPW | WDTHOLD;
  MAP_GPIO_setAsPeripheralModuleFunctionOutputPin(
      GPIO_PORT_PJ, GPIO_PIN3 | GPIO_PIN2, GPIO_PRIMARY_MODULE_FUNCTION);
  MAP_GPIO_setAsPeripheralModuleFunctionOutputPin(
      GPIO_PORT_PJ, GPIO_PIN0 | GPIO_PIN1, GPIO_PRIMARY_MODULE_FUNCTION);
  CS_setExternalClockSourceFrequency(32768, 48000000);

  MAP_PCM_setCoreVoltageLevel(PCM_VCORE1);

  MAP_FlashCtl_setWaitState(FLASH_BANK0, 1);
  MAP_FlashCtl_setWaitState(FLASH_BANK1, 1);

  CS_startHFXT(false);
  CS_startLFXT(CS_LFXT_DRIVE3);

  MAP_CS_initClockSignal(CS_MCLK, CS_HFXTCLK_SELECT, CS_CLOCK_DIVIDER_1);
  MAP_CS_initClockSignal(CS_SMCLK, CS_HFXTCLK_SELECT, CS_CLOCK_DIVIDER_1);
}

Key key;
static k_timer red_led_timer;
static k_timer colorful_led_timer;
uint8_t frequency_counter = 0;
uint8_t colorful_led_status = 0b00000000;

static inline void update_colorful_led() {
  colorful_led_status = (colorful_led_status + 1) % 8;
  switch (colorful_led_status) {
  case 0b000:
    LED_R_Off();
    LED_G_Off();
    LED_B_Off();
    break;
  case 0b001:
    LED_R_On();
    LED_G_Off();
    LED_B_Off();
    break;
  case 0b010:
    LED_R_Off();
    LED_G_On();
    LED_B_Off();
    break;
  case 0b011:
    LED_R_On();
    LED_G_On();
    LED_B_Off();
    break;
  case 0b100:
    LED_R_Off();
    LED_G_Off();
    LED_B_On();
    break;
  case 0b101:
    LED_R_On();
    LED_G_Off();
    LED_B_On();
    break;
  case 0b110:
    LED_R_Off();
    LED_G_On();
    LED_B_On();
    break;
  case 0b111:
    LED_R_On();
    LED_G_On();
    LED_B_On();
    break;
  }
}

int main(void) {
  SysInit();
  LED_Init();
  LED_RED_On();
  k_timer_init(&red_led_timer, [](auto) { LED_RED_Tog(); }, nullptr);
  k_timer_init(
      &colorful_led_timer, [](auto) { update_colorful_led(); }, nullptr);
  k_timer_start(&colorful_led_timer, K_NO_WAIT, K_MSEC(200));

  while (true) {
    const auto key_state = key.key_handler();
    // key1 control the blink frequency of red led and it has 5 levels
    if (key_state & 0b00000001) {
      frequency_counter = (frequency_counter + 1) % 6;
      if (frequency_counter == 0) {
        frequency_counter = 0;
        k_timer_stop(&red_led_timer);
        LED_RED_Off();
      } else {
        k_timer_start(&red_led_timer, K_NO_WAIT,
                      K_MSEC(frequency_counter * 200));
      }
    }

    // key2 control the colorful led change
    if (key_state & (0b00000001 << 1)) {
      if (colorful_led_timer.status) {
        k_timer_stop(&colorful_led_timer);
      }
      update_colorful_led();
    }
  }
}