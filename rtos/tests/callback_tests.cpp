#include "rtos/callbacks.h"

#include <cstddef>

#include "FreeRTOS/FreeRTOS.h"
#include "FreeRTOS/task.h"
#include "gtest/gtest.h"

namespace midsun::rtos {
namespace {

template <auto Setter, auto Hook>
struct Callback {
  static constexpr auto kSetter = Setter;

  static void Trigger() {
    []<typename... Args>(void (*hook)(Args...)) {
      hook(Args{}...);
    }(Hook);
  }
};

using CallbackTypes = ::testing::Types<
    Callback<SetIdleCallback, vApplicationIdleHook>,
    Callback<SetStackOverflowCallback, vApplicationStackOverflowHook>>;

}  // namespace

template <typename T>
class CallbacksTest : public ::testing::Test {};

TYPED_TEST_SUITE(CallbacksTest, CallbackTypes);

TYPED_TEST(CallbacksTest, CallsCallbackIfRegistered) {
  auto calls = std::size_t{0U};
  TypeParam::kSetter([&calls](auto&&...) { calls++; });

  TypeParam::Trigger();
  EXPECT_EQ(calls, 1U);
}

}  // namespace midsun::rtos
