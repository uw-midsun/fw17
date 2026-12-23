#include "drivers/stm32/g4/system.h"

#include "FreeRTOS/FreeRTOS.h"
#include "FreeRTOS/task.h"
#include "stm32g4xx_hal/stm32g4xx_hal.h"

extern "C" {

void xPortSysTickHandler(void);

void SysTick_Handler(void) {
  HAL_IncTick();

  // TODO(LorenzoG): Clock FreeRTOS using a perepheral timer
  if(xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED) {
    // Assumes that the FreeRTOS tick rate is configured correctly in line with the system time base.
    xPortSysTickHandler();
  }
}

// Required syscalls.
void _init(void) {}
void _fini(void) {}
}

namespace midsun::drivers::stm32::g4::system {

void Init() { HAL_Init(); }

}  // namespace midsun::drivers::stm32::g4::system
