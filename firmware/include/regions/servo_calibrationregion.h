#ifndef SERVO_CALIBRATION_H
#define SERVO_CALIBRATION_H

#include "display_region.h"
#include "config.h"

namespace ModFirmWare
{
}

namespace KitchenClock
{
  class ServoCalibrationRegion : public ModFirmWare::DisplayRegion
  {
  public:
    ServoCalibrationRegion(ModFirmWare::TFTDisplay *display,  ModFirmWare::DisplayRegion::window_t window);

    void updateCanvas() override;
    void updatePW(int pw) { newvalues = true; this->pw = pw; };

  protected:
    bool isUpdated() const { return newvalues;}

  private:
    bool newvalues;
    int pw;
  };
}

#endif // TEMPREGION_H