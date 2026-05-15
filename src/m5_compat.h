#pragma once
// M5Unified port shim. Maps the M5StickCPlus library surface this firmware
// was written against onto the M5Unified API used by the Plus 2 (no AXP192,
// BMI270 IMU, BM8563 RTC, GPIO buzzer).
#include <M5Unified.h>

// M5GFX (M5.Lcd) and M5Canvas (sprite) share lgfx::LGFXBase as their common
// base. Aliasing TFT_eSPI to LGFXBase lets the firmware pass either one as
// a "TFT_eSPI*" the way it did against the original library.
typedef lgfx::LGFXBase TFT_eSPI;
typedef M5Canvas TFT_eSprite;

// Old M5StickCPlus RTC structs. Plus 2 RTC API uses lowercase fields and a
// different field order, so we shim get/set rather than alias the type.
struct RTC_TimeTypeDef { uint8_t Hours, Minutes, Seconds; };
struct RTC_DateTypeDef { uint8_t WeekDay, Month, Date; uint16_t Year; };

inline void rtcGetTime(RTC_TimeTypeDef* t) {
  m5::rtc_time_t tt; M5.Rtc.getTime(&tt);
  t->Hours = tt.hours; t->Minutes = tt.minutes; t->Seconds = tt.seconds;
}
inline void rtcSetTime(const RTC_TimeTypeDef* t) {
  m5::rtc_time_t tt; tt.hours = t->Hours; tt.minutes = t->Minutes; tt.seconds = t->Seconds;
  M5.Rtc.setTime(&tt);
}
inline void rtcGetDate(RTC_DateTypeDef* d) {
  m5::rtc_date_t dd; M5.Rtc.getDate(&dd);
  d->WeekDay = dd.weekDay; d->Month = dd.month; d->Date = dd.date; d->Year = dd.year;
}
inline void rtcSetDate(const RTC_DateTypeDef* d) {
  m5::rtc_date_t dd;
  dd.weekDay = d->WeekDay; dd.year = d->Year; dd.month = d->Month; dd.date = d->Date;
  M5.Rtc.setDate(&dd);
}

// AXP192 power chip → Plus 2 GPIO power. Battery via Power_Class; current
// and chip-temp aren't exposed (no AXP), VBUS is binary via isCharging().
inline float axpBatVoltage()  { return M5.Power.getBatteryVoltage() / 1000.0f; }
inline int   axpBatCurrent()  { return 0; }
inline float axpVBusVoltage() { return M5.Power.isCharging() ? 5.0f : 0.0f; }
inline void  axpPowerOff()    { M5.Power.powerOff(); }
inline void  axpScreenBreath(uint8_t level) { M5.Lcd.setBrightness(level); }
inline void  axpSetLDO2(bool on) { if (on) M5.Lcd.wakeup(); else M5.Lcd.sleep(); }
inline int   axpTemp()        { return 25; }
