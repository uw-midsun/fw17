#include "rtos/callbacks.h"

#include <cstddef>

#include "FreeRTOS/FreeRTOS.h"
#include "FreeRTOS/task.h"
#include "gtest/gtest.h"

namespace midsun::rtos {

TEST(CallbackTest, IdleCallback) {
  auto calls = std::size_t{0U};
  SetIdleCallback([&calls] { calls++; });
  vApplicationIdleHook();
  EXPECT_EQ(calls, 1U);
}

TEST(CallbackTest, StackOverflowCallback) {
  auto calls = std::size_t{0U};
  SetStackOverflowCallback([&calls](TaskHandle_t, const char*) { calls++; });
  vApplicationStackOverflowHook(nullptr, nullptr);
  EXPECT_EQ(calls, 1U);
}

}  // namespace midsun::rtos
