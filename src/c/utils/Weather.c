#include <pebble.h>
#include "Weather.h"


// The weather icons, U+F000 + each byte (all in WeatherIcons' U+F0xx range): a byte each, rather
// than a pointer and a 4-byte string each (aplite is short of memory)
static const uint8_t weather_conditions[] = {
  0x7B, // 'unknown': 0,
  0x0E, //thunderstorm with light rain: 1
  0x2C, //thunderstorm with light rain: 2
  0x10, //thunderstorm with rain: 3
  0x2D, //thunderstorm with rain: 4
  0x1E, //thunderstorm with heavy rain: 5
  0x1E, //thunderstorm with heavy rain: 6
  0x05, //light thunderstorm: 7
  0x25, //light thunderstorm: 8
  0x1E, //thunderstorm: 9
  0x1E, //thunderstorm: 10
  0x1E, //heavy thunderstorm: 11
  0x1E, //heavy thunderstorm: 12
  0x1E, //ragged thunderstorm: 13
  0x1E, //ragged thunderstorm: 14
  0x0E, //thunderstorm with light drizzle: 15
  0x2C, //thunderstorm with light drizzle: 16
  0x0E, //thunderstorm with drizzle: 17
  0x2C, //thunderstorm with drizzle: 18
  0x1D, //thunderstorm with heavy drizzle: 19
  0x1D, //thunderstorm with heavy drizzle: 20
  0x0B, //light intensity drizzle: 21
  0x2B, //light intensity drizzle: 22
  0x1C, //drizzle: 23
  0x1C, //drizzle: 24
  0x1A, //heavy intensity drizzle: 25
  0x1A, //heavy intensity drizzle: 26
  0x0B, //light intensity drizzle rain: 27
  0x2B, //light intensity drizzle rain: 28
  0x0B, //drizzle rain: 29
  0x29, //drizzle rain: 30
  0x19, //heavy intensity drizzle rain: 31
  0x19, //heavy intensity drizzle rain: 32
  0x1A, //shower rain and drizzle: 33
  0x1A, //shower rain and drizzle: 34
  0x1A, //heavy shower rain and drizzle: 35
  0x1A, //heavy shower rain and drizzle: 36
  0x0B, //shower drizzle: 37
  0x2B, //shower drizzle: 38
  0x1A, //light rain: 39
  0x1A, //light rain: 40
  0x19, //moderate rain: 41
  0x19, //moderate rain: 42
  0x19, //heavy intensity rain: 43
  0x19, //heavy intensity rain: 44
  0x19, //very heavy rain: 45
  0x19, //very heavy rain: 46
  0x18, //extreme rain: 47
  0x18, //extreme rain: 48
  0x17, //freezing rain: 49
  0x17, //freezing rain: 50
  0x1A, //light intensity shower rain: 51
  0x1A, //light intensity shower rain: 52
  0x1A, //shower rain: 53
  0x1A, //shower rain: 54
  0x1A, //heavy intensity shower rain: 55
  0x1A, //heavy intensity shower rain: 56
  0x18, //ragged shower rain: 57
  0x18, //ragged shower rain: 58
  0x0A, //light snow: 59
  0x2A, //light snow: 60
  0x1B, //Snow: 61
  0x1B, //Snow: 62
  0x76, //Heavy snow: 63
  0x76, //Heavy snow: 64
  0x17, //Sleet: 65
  0x17, //Sleet: 66
  0xB2, //Light shower sleet: 67
  0xB4, //Light shower sleet: 68
  0xB5, //Shower sleet: 69
  0xB5, //Shower sleet: 70
  0x06, //Light rain and snow: 71
  0x26, //Light rain and snow: 72
  0x17, //Rain and snow: 73
  0x17, //Rain and snow: 74
  0x0A, //Light shower snow: 75
  0x2A, //Light shower snow: 76
  0x0A, //Shower snow: 77
  0x2A, //Shower snow: 78
  0x76, //Heavy shower snow: 79
  0x76, //Heavy shower snow: 80
  0x03, //mist: 81
  0x4A, //mist: 82
  0x62, //Smoke: 83
  0x62, //Smoke: 84
  0xB6, //Haze: 85
  0x23, //Haze: 86
  0x82, //sand/ dust whirls: 87
  0x82, //sand/ dust whirls: 88
  0x14, //fog: 89
  0x14, //fog: 90
  0x82, //sand: 91
  0x82, //sand: 92
  0x82, //dust: 93
  0x82, //dust: 94
  0xC8, //volcanic ash: 95
  0xC8, //volcanic ash: 96
  0x11, //squalls: 97
  0x11, //squalls: 98
  0x56, //tornado: 99
  0x56, //tornado: 100
  0x0D, //clear sky: 101
  0x2E, //clear sky: 102
  0x0C, //few clouds: 11-25%: 103
  0x81, //few clouds: 11-25%: 104
  0x02, //scattered clouds: 25-50%: 105
  0x86, //scattered clouds: 25-50%: 106
  0x41, //broken clouds: 51-84%: 107
  0x41, //broken clouds: 51-84%: 108
  0x13, //overcast clouds: 85-100%: 109
  0x13, //overcast clouds: 85-100%: 110
  0x56, //tornado: 111
  0x1D, //storm-showers: 112
  0x73, //hurricane: 113
  0x76, //snowflake-cold: 114
  0x72, //hot: 115
  0x50, //windy: 116
  0x15, //hail: 117
  0x50, //strong-wind: 118
};

static char* wind_direction[] = {
    "\U0000F044",//'North': 0,
    "\U0000F043", //'NNE': 1,
     "\U0000F043",//'NE': 2,
     "\U0000F043",//'ENE': 3,
     "\U0000F048",//'East': 4,
     "\U0000F087",//'ESE': 5,
     "\U0000F087",//'SE': 6,
     "\U0000F087",//'SSE': 7,
     "\U0000F058",//'South': 8,
     "\U0000F057",//'SSW': 9,
     "\U0000F057",//'SW': 10,
     "\U0000F057",//'WSW': 11,
     "\U0000F04D",//'West': 12,
     "\U0000F088",//'WNW': 13,
     "\U0000F088",//'NW': 14,
     "\U0000F088",//'NNW': 15,
     "\U0000F04B", //'Variable': 16
};

// Index is round(next-hour rainfall in mm), clamped to 0-10 (see rainAmountIndex() in
// weather.js): 0 = under 0.5mm, 1 = 0.5-1.5mm, ..., 10 = 9.5mm or more.
static char* rain_amount[] = {
    "\U0000F0F6",// 0: < 0.5mm, umbrella with "0"
    "\U0000F0F7",// 1: 0.5-1.5mm, umbrella with "1"
    "\U0000F0F8",// 2: 1.5-2.5mm, umbrella with "2"
    "\U0000F0F9",// 3: 2.5-3.5mm, umbrella with "3"
    "\U0000F0FA",// 4: 3.5-4.5mm, umbrella with "4"
    "\U0000F0FB",// 5: 4.5-5.5mm, umbrella with "5"
    "\U0000F0FC",// 6: 5.5-6.5mm, umbrella with "6"
    "\U0000F0FD",// 7: 6.5-7.5mm, umbrella with "7"
    "\U0000F0FE",// 8: 7.5-8.5mm, umbrella with "8"
    "\U0000F0FF",// 9: 8.5-9.5mm, umbrella with "9"
    "\U0000F100",// 10: >= 9.5mm, umbrella with "10"
    "\U0000F084", //'unknown amount' (idx out of range), plain umbrella icon
};



static char* moon_phase[] ={
  "\U0000F095",//'wi-moon-new':0,
  "\U0000F096",//'wi-moon-waxing-crescent-1',1,
  "\U0000F097",//'wi-moon-waxing-crescent-2',2,
  "\U0000F098",//'wi-moon-waxing-crescent-3',3,
  "\U0000F099",//'wi-moon-waxing-crescent-4',4,
  "\U0000F09A",//'wi-moon-waxing-crescent-5',5,
  "\U0000F09B",//'wi-moon-waxing-crescent-6',6,
  "\U0000F09C",//'wi-moon-first-quarter',7,
  "\U0000F09D",//'wi-moon-waxing-gibbous-1',8,
  "\U0000F09E",//'wi-moon-waxing-gibbous-2',9,
  "\U0000F09F",//'wi-moon-waxing-gibbous-3',10,
  "\U0000F0A0",//'wi-moon-waxing-gibbous-4',11,
  "\U0000F0A1",//'wi-moon-waxing-gibbous-5',12,
  "\U0000F0A2",//'wi-moon-waxing-gibbous-6',13,
  "\U0000F0A3",//'wi-moon-full',14,
  "\U0000F0A4",//'wi-moon-waning-gibbous-1',15,
  "\U0000F0A5",//'wi-moon-waning-gibbous-2',16,
  "\U0000F0A6",//'wi-moon-waning-gibbous-3',17,
  "\U0000F0A7",//'wi-moon-waning-gibbous-4',18,
  "\U0000F0A8",//'wi-moon-waning-gibbous-5',19,
  "\U0000F0A9",//'wi-moon-waning-gibbous-6',20,
  "\U0000F0AA",//'wi-moon-third-quarter',21,
  "\U0000F0AB",//'wi-moon-waning-crescent-1',22,
  "\U0000F0AC",//'wi-moon-waning-crescent-2',23,
  "\U0000F0AD",//'wi-moon-waning-crescent-3',24,
  "\U0000F0AE",//'wi-moon-waning-crescent-4',25,
  "\U0000F0AF",//'wi-moon-waning-crescent-5',26,
  "\U0000F0B0",//'wi-moon-waning-crescent-6',27,
  "\U0000F095",//'wi-moon-new',28,
};


// (the text is valid until the next call: callers copy it straight away)
const char* safe_weather_condition(int idx) {
  static char glyph[4];
  int max = (int)sizeof(weather_conditions);
  int low = weather_conditions[(idx < 0 || idx >= max) ? 0 : idx];   // (0: "unknown")
  glyph[0] = (char)0xEF;   // U+F0xx in UTF-8
  glyph[1] = (char)(0x80 | (low >> 6));
  glyph[2] = (char)(0x80 | (low & 0x3F));
  glyph[3] = 0;
  return glyph;
}
const char* safe_wind_direction(int idx) {
  int max = (int)(sizeof(wind_direction) / sizeof(wind_direction[0]));
  if (idx < 0 || idx >= max) return wind_direction[16]; // "Variable"
  return wind_direction[idx];
}
const char* safe_moon_phase(int idx) {
  int max = (int)(sizeof(moon_phase) / sizeof(moon_phase[0]));
  if (idx < 0 || idx >= max) return moon_phase[0]; // new moon
  return moon_phase[idx];
}

const char* safe_rain_amount(int idx) {
  int max = (int)(sizeof(rain_amount) / sizeof(rain_amount[0]));
  if (idx < 0 || idx >= max) return rain_amount[16]; // "Variable"
  return rain_amount[idx];
}
