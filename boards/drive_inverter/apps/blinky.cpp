#include <chrono>
#include <string_view>

#include "boards/drive_inverter/drive_inverter.h"
#include "drivers/gpio.h"
#include "rtos/scheduler.h"
#include "rtos/task.h"

namespace {

struct BlinkyTask {
  static constexpr auto kName = std::string_view{"Blinky"};
  static constexpr auto kPeriod = std::chrono::milliseconds{200};
  static constexpr auto kStackSize = midsun::rtos::StackSize::Bytes512;
  static constexpr auto kPriority = midsun::rtos::TaskPriority::Low;

  void Run() { pin->Toggle(); }

  midsun::drivers::gpio::OutputPin* pin;
};

}

int main() {
  static auto board = midsun::boards::drive_inverter::Init();
  static auto scheduler = midsun::rtos::Scheduler{BlinkyTask{&board.blinky_pin}};
  scheduler.Start();
}
