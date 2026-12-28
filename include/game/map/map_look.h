// what a map file and the event scripts say about the look of the map (SetSight, SetWeather, SetFog, SetDiffuse and
// SetAmbient). a suspended game keeps it (MapSaveLook)
#ifndef GAME_MAP_LOOK_H
#define GAME_MAP_LOOK_H

// how much of the map the player sees. with the two kinds of fog of war only what its units see is lit, the rest is half or
// three quarters dark. a map file asks for it, but only the hard mode has it. 3 is what a map starts with
typedef enum MapSight {
  SIGHT_ALL,
  SIGHT_FOG,
  SIGHT_DARK_FOG,
  SIGHT_3
} MapSight;

// what the weather puts on the map (MapWeatherSetEffect). a battle has its sky by the same number, from the table
// "BattleSkyData" of FE8Data.bin, in brackets here
typedef enum MapWeather {
  WEATHER_CLEAR,
  // shadows of clouds on the ground (cloudy_01)
  WEATHER_CLOUDS,
  // cloudy_01
  WEATHER_RAIN,
  WEATHER_LIGHT_RAIN,
  WEATHER_HEAVY_RAIN,
  WEATHER_SNOW,
  WEATHER_LIGHT_SNOW,
  WEATHER_BLIZZARD,
  // sandstorm_01
  WEATHER_SANDSTORM,
  // the numbers up to the last one do nothing on the map but for the waves of a ship: 9 and 11 are cloudy_01, 12 night_01,
  // 13 sunset_01 and 15 mountain_01, 14 has no sky
  WEATHER_CLOUDY,
  // sky_01, as for clear weather
  WEATHER_WAVES,
  WEATHER_CLOUD_SHADOWS = 0x11
} MapWeather;

// the bits of lbl_8037552B: the camera isn't pulled to the middle of the map (SetPullCursor), it doesn't go close to a battle
// (SetOnBtFocus), the player can't move it (SetCamSuspend)
#define CAMERA_NOT_PULLED 0x1
#define CAMERA_IGNORES_BATTLES 0x2
#define CAMERA_LOCKED 0x4

PORT_C_BEGIN
// 1, the version of this state in a suspended game
extern u8 lbl_80375528;
// a MapSight
extern u8 lbl_80375529;
// what a script asks of the map camera
extern u8 lbl_8037552B;
// the mist in the distance: its kind (0 for none), and the tiles where it begins and where it hides everything
extern u8 lbl_8037552C;
// where the light comes from, turned around the y and the z axis, in degrees
extern s8 lbl_80375534;
extern s8 lbl_80375535;
PORT_C_END
// a MapWeather
extern u8 MAP_WEATHER;
extern s8 lbl_8037552D;
extern s8 lbl_8037552E;
// the current map (Obj8037554C)
extern void *lbl_8037554C;
#endif
