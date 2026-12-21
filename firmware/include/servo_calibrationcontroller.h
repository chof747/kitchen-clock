#ifndef SERVO_CALIBRATION_CONTROLLER_H
#define SERVO_CALIBRATION_CONTROLLER_H

#include "idleablecontroller.h"
#include "controlunit.h"
#include "regions/servo_calibrationregion.h"

namespace ModFirmWare
{
  class Servo;
};

namespace KitchenClock
{
  class ServoCallibrationController : public ModFirmWare::IdleableController, protected ControlUnit
  {
  public:
    ServoCallibrationController(ModFirmWare::Controller *idleController,
                                ModFirmWare::RotaryEncoder *rotaryEncoder,
                                ModFirmWare::GPIOButton *rotaryButton,
                                ModFirmWare::GPIOButton *modeButton,
                                ModFirmWare::Servo *servo,
                                ModFirmWare::TFTDisplay *display,
                                ModFirmWare::DisplayRegion::window_t window);

    void activate() override;
    void deactivate() override;

  protected:
    void onRotaryCw(long counter);
    void onRotaryCCw(long counter);
    void onRotaryClick(const uint16_t state, ModFirmWare::Buttons::click_t type);
    void onModeClick(const uint16_t state, ModFirmWare::Buttons::click_t type);
    void onAnyEvent();

    void updatePw();

    ServoCalibrationRegion region;
    ModFirmWare::Servo *servo;
    int pw;
    int multiplier;
  };
};
#endif // SERVO_CALIBRATION_CONTROLLER_H