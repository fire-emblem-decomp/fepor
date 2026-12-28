#ifndef FEPOR_PORT_PAGE_TEXT_HPP
#define FEPOR_PORT_PAGE_TEXT_HPP

#include "port_pc_text.hpp"

#include <string>

// the words of the port's own page (Controls, Textures and Help) in the game's five languages. no native speaker has read
// them. no game calls, so a test can measure every line with the disc's font
namespace fepor_page {

enum class Word {
  Controls, Textures, Help, Keyboard, Controller, Elsewhere, LinkHelp, Confirm, Cancel, NextUnit, Status, MapMenu,
  Conditions, Zoom, NextPage, Cursor, Camera, Dpad, Menu, WayUp, WayDown, WayLeft, WayRight, ConfirmHelp, CancelHelp,
  NextUnitHelp, StatusHelp, MapMenuHelp, ConditionsHelp, ZoomHelp, NextPageHelp, CursorHelp, CameraHelp, DpadHelp, MenuHelp,
  PortHelp, PortAuto, PortNone, StickZone, CameraZone, Trigger, StickZoneHelp, CameraZoneHelp,
  TriggerHelp, ResetKeys, ResetPad, ClearKeys, ClearPad, ResetKeysHelp, ResetPadHelp, ClearKeysHelp, ClearPadHelp,
  Again, Done, PressKey, PressButton, WaitHelp, Taken, Refused, NoConfirm, ReadAgain, ReadAgainHelp, PackFolder, DumpFolder,
  DumpLive, NoFolder, ResetOptions, ResetOptionsHelp, Version, UserFolder, GuideFile, Select, Change, Clear, Back,
  Page, Up, Down, Left, Right, KeyEnter, KeySpace, KeyDelete, KeyEscape, StickLeft, StickRight, Count
};

// in the codes of the game's font
std::string word(Word WORD, fepor_pc::Lang LANG);

// a slot of the controls by its key ("a", "stick_up"), as the player knows it, and what it does
std::string slot_name(const std::string &KEY, fepor_pc::Lang LANG);
std::string slot_help(const std::string &KEY, fepor_pc::Lang LANG);

// what this build is called, "development build" when the build was given no name
std::string version();

} // namespace fepor_page

#endif
