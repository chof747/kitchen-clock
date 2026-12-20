#include "regions/servo_calibrationregion.h"

#include "fonts/tahoma18pt.h"


using namespace KitchenClock;
using namespace ModFirmWare;

ServoCalibrationRegion::ServoCalibrationRegion(ModFirmWare::TFTDisplay *display,  ModFirmWare::DisplayRegion::window_t window)
:DisplayRegion(window, display),
 pw(0),
 newvalues(false)
 //******************************************************************************
 {

 }

 void ServoCalibrationRegion::updateCanvas()
 //******************************************************************************
 {
    if (newvalues)
    {
      char buffer[50];
      auto *gfx = display();
      gfx->fillScreen(0); // Clear screen

      sprintf(buffer, "pw = %d", pw);

      gfx->setFont(&tahoma18pt8b);
      gfx->setCursor(10,20);
      gfx->print(buffer);

      newvalues = false;
    }
 }

