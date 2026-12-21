#include "servo_calibrationcontroller.h"
#include "servo.h"
#include "tftdisplay.h"
#include "config.h"


using namespace ModFirmWare;
using namespace KitchenClock;

ServoCallibrationController::ServoCallibrationController(ModFirmWare::Controller *idleController,
  ModFirmWare::RotaryEncoder *rotaryEncoder,
  ModFirmWare::GPIOButton *rotaryButton,
  ModFirmWare::GPIOButton *modeButton,
  ModFirmWare::Servo *servo,
  ModFirmWare::TFTDisplay *display,
  ModFirmWare::DisplayRegion::window_t window)
  :IdleableController(idleController),
   ControlUnit(rotaryEncoder, rotaryButton, modeButton, display),
   servo(servo),
   region(display, window),
   pw(0),
   multiplier(1)
 //******************************************************************************
  {

  }


void ServoCallibrationController::activate()
 //******************************************************************************
{
  IdleableController::activate();

  display->registerRegion(&region, true);
  takeOverControls();

  pw = SERVO_MIN_PULSE;
  servo->clearCalibration();
  servo->addCalibrationPoint(SERVO_MIN_PULSE, SERVO_MIN_PULSE);
  servo->addCalibrationPoint(SERVO_MAX_PULSE, SERVO_MAX_PULSE);
  updatePw();
}

void ServoCallibrationController::deactivate()
//******************************************************************************
{
  pw = 2500;
  updatePw();
  servo->disable();
  IdleableController::deactivate();
}

void ServoCallibrationController::onRotaryCw(long counter)
//******************************************************************************
{
  pw = pw + multiplier;
  logger->debug("servocal", "pw = %d", pw);
  updatePw();
}

void ServoCallibrationController::onRotaryCCw(long counter)
//******************************************************************************
{
  pw = pw - multiplier;
  logger->debug("servocal", "pw = %d", pw);
  updatePw();
}

void ServoCallibrationController::onRotaryClick(const uint16_t state, ModFirmWare::Buttons::click_t type)
//******************************************************************************
{
  multiplier = (multiplier < 100) ? multiplier * 10 : 1;
}


void ServoCallibrationController::onModeClick(const uint16_t state, ModFirmWare::Buttons::click_t type)
//******************************************************************************
{
  gotoPrev();
}

void ServoCallibrationController::onAnyEvent()
//****************************************************************************************
{
  watchdog();
}

void ServoCallibrationController::updatePw()
//****************************************************************************************
{
  pw = constrain(pw, SERVO_MIN_PULSE, SERVO_MAX_PULSE);
  region.updatePW(pw);
  servo->moveToPosition(pw);
}
