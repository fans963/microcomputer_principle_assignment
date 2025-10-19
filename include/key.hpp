#pragma once

#include "driverlib/gpio.h"
#include "driverlib/rom_map.h"
#include "inc/msp432p401r.h"
#include "zephyr/kernel.h"
#include <cstdint>

#define KEY1 BITBAND_PERI(P1IN, 1)
#define KEY2 BITBAND_PERI(P1IN, 4)

class Key {
public:
  Key() {
    MAP_GPIO_setAsInputPinWithPullUpResistor(GPIO_PORT_P1,
                                             GPIO_PIN1 + GPIO_PIN4);
  }

  static inline uint8_t key_handler() {
    uint8_t result = 0b00000000;
    constexpr uint32_t debounce_ms = 200;
    const auto now = k_uptime_get_32();
    static uint32_t last_time = 0;

    if (KEY2 == 0 || KEY1 == 0) {
      if ((now - last_time) < debounce_ms) {
        return 0;
      }
      last_time = now;
      if (KEY1 == 0)
        result |= 0b00000001;
      if (KEY2 == 0)
        result |= (0b00000001 << 1);
    }
    return result;
  }
};
