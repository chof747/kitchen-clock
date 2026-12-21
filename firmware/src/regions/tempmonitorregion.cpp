#include "regions/tempmonitorregion.h"
#include "regions/regionshelper.h"
#include "tempprobe.h"
#include "view/icons.h"
#include "view/memory_icon.h"
#include "fonts/tahoma7pt.h"

using namespace KitchenClock;
using namespace ModFirmWare;

MemoryIcon iconTargetSmall(16, 16, iconTarget16x16);


TempMonitorRegion::TempMonitorRegion(ModFirmWare::TFTDisplay *display,
                                     ModFirmWare::DisplayRegion::window_t window)
    : DisplayRegion(window, display),
      settingsMode(false),
      newvalues(false),
      probe(nullptr),
      range(range_t::OFF)
//******************************************************************************
{
}

void KitchenClock::TempMonitorRegion::updateCanvas()
//******************************************************************************
{
  if (newvalues)
  {
    char buffer[50];
    auto *gfx = display();
    gfx->fillScreen(0); // Clear screen

    if (settingsMode)
    {

    }
    else
    {
      bool withdegrees = false;
      if (probe->isReadingValid())
      {
        float t = probe->getTemperatureC();
        sprintf(buffer, "%.1f",t);
        withdegrees = true;
      }
      else
      {
        sprintf(buffer, "no value");
      }

      int nexty = printBlock(this, buffer, 2, 0, 30, withdegrees, true);

      if (!isnanf(probe->getTarget()))
      {
        sprintf(buffer, "%f %cC", probe->getTarget(), 176);

        gfx->setFont(&tahoma7pt8b);
        int w = getTextWidth(buffer);
        int x = (width() - 16 - 2 - w) / 2;

        gfx->drawBitmap(x, nexty + 4, iconTargetSmall.getBitmap(), 16, 16, 0xFFFF);
        gfx->setCursor(x + 16 + 2, nexty + 2 + 16);
        gfx->print(buffer);
      }

    }
  }

  newvalues = false;
}

void TempMonitorRegion::setProbe(TempProbe *probe)
//******************************************************************************
{
  this->probe = probe;
}

void TempMonitorRegion::setRange(range_t range)
//******************************************************************************
{
  this->range = range;
}

void TempMonitorRegion::enableSettingsMode(const bool setting)
//******************************************************************************
{
  settingsMode = setting;
}

bool TempMonitorRegion::isUpdated() const
//******************************************************************************
{
  return newvalues;
}
