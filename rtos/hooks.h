#pragma once

#include <functional>

#include "FreeRTOS/FreeRTOS.h"
#include "FreeRTOS/task.h"

namespace midsun::rtos {

// TODO(LorenzoG): Utilize a macro or something to do this, so that we don't need to use a function pointer.
void SetIdleCallback(std::function<void()> callback);
void SetStackOverflowCallback(std::function<void(TaskHandle_t, const char*)> callback);

}  // namespace midsun::rtos
