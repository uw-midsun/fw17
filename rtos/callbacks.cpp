#include "rtos/callbacks.h"

#include <functional>
#include <utility>

#include "FreeRTOS/FreeRTOS.h"
#include "FreeRTOS/task.h"

namespace midsun::rtos {
namespace {

auto idle_hook_callback = std::function<void()>{};
auto stack_overflow_callback = std::function<void(TaskHandle_t, const char*)>{};

}

void SetIdleCallback(std::function<void()> callback) {
  idle_hook_callback = std::move(callback);
}

void SetStackOverflowCallback(std::function<void(TaskHandle_t, const char*)> callback) {
  stack_overflow_callback = std::move(callback);
}

}

extern "C" {
  void vApplicationIdleHook() {
    const auto& callback = midsun::rtos::idle_hook_callback;
    if (callback) {
      callback();
    }
  }

  void vApplicationStackOverflowHook(TaskHandle_t task, char* task_name) {
    const auto& callback = midsun::rtos::stack_overflow_callback;
    if (callback) {
      callback(task, task_name);
    }
  }
}
