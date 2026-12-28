// keeps the whole window on the screen, see include/game/port_window.h
#include "game/port_window.h"

#include "port_window_fit.hpp"

#include <dolphin/vi.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_properties.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellscalingapi.h>
#pragma comment(lib, "shcore.lib")
#endif

namespace {

using namespace fepor_window;

constexpr int DEFAULT_WIDTH = 1280;
constexpr int DEFAULT_HEIGHT = 960;

// where this file last put the window. anywhere else the player moved it
int PLACED_X;
int PLACED_Y;
bool PLACED;
// the size chosen in full screen, which the window gets when it is back, 0 for none
int NEXT_WIDTH;
int NEXT_HEIGHT;

bool test_area(Rect &AREA) {
  const char *VALUE = std::getenv("FEPOR_TEST_WINDOW_AREA");
  return VALUE && std::sscanf(VALUE, "%d,%d,%d,%d", &AREA.X, &AREA.Y, &AREA.W, &AREA.H) == 4 && AREA.W > 0 && AREA.H > 0;
}

bool managed() {
  static const bool ON = [] {
    Rect AREA;
    const char *MODE = std::getenv("FEPOR_WINDOW");
    return test_area(AREA) || !(MODE && std::strcmp(MODE, "background") == 0);
  }();
  return ON;
}

Rect usable_area(SDL_DisplayID DISPLAY) {
  Rect AREA;
  if (test_area(AREA)) return AREA;
  SDL_Rect BOUNDS;
  if (!SDL_GetDisplayUsableBounds(DISPLAY, &BOUNDS)) return {0, 0, 0, 0};
  return {BOUNDS.x, BOUNDS.y, BOUNDS.w, BOUNDS.h};
}

std::vector<Rect> usable_areas() {
  std::vector<Rect> AREAS;
  Rect AREA;
  if (test_area(AREA)) return {AREA};
  int COUNT = 0;
  SDL_DisplayID *DISPLAYS = SDL_GetDisplays(&COUNT);
  for (int i = 0; i < COUNT; i++) AREAS.push_back(usable_area(DISPLAYS[i]));
  SDL_free(DISPLAYS);
  return AREAS;
}

// false while the system has not drawn a frame yet
bool read_window(SDL_Window *WINDOW, Rect &CLIENT, Frame &FRAME) {
  return SDL_GetWindowPosition(WINDOW, &CLIENT.X, &CLIENT.Y) && SDL_GetWindowSize(WINDOW, &CLIENT.W, &CLIENT.H) &&
         SDL_GetWindowBordersSize(WINDOW, &FRAME.TOP, &FRAME.LEFT, &FRAME.BOTTOM, &FRAME.RIGHT);
}

// gives the window the client size WIDTH x HEIGHT, or keeps the one it has for 0, and brings it into its display
void place(const char *WHY, int WIDTH, int HEIGHT) {
  SDL_Window *WINDOW = aurora_get_window();
  Rect CLIENT;
  Frame FRAME;
  if (!WINDOW || (SDL_GetWindowFlags(WINDOW) & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_MINIMIZED)) ||
      !read_window(WINDOW, CLIENT, FRAME)) {
    return;
  }
  const Rect AREA = usable_area(SDL_GetDisplayForWindow(WINDOW));
  if (!AREA.W || !AREA.H) return;
  Rect WANTED = CLIENT;
  if (WIDTH) {
    WANTED.W = WIDTH;
    WANTED.H = HEIGHT;
  }
  WANTED = fit(WANTED, FRAME, AREA);
  if (WANTED.W != CLIENT.W || WANTED.H != CLIENT.H) SDL_SetWindowSize(WINDOW, WANTED.W, WANTED.H);
  if (WANTED.X != CLIENT.X || WANTED.Y != CLIENT.Y) SDL_SetWindowPosition(WINDOW, WANTED.X, WANTED.Y);
  PLACED = SDL_GetWindowPosition(WINDOW, &PLACED_X, &PLACED_Y);
  std::printf("fepor: window %s, client %d,%d %dx%d, frame %d %d %d %d, usable %d,%d %dx%d\n", WHY, WANTED.X, WANTED.Y,
              WANTED.W, WANTED.H, FRAME.LEFT, FRAME.TOP, FRAME.RIGHT, FRAME.BOTTOM, AREA.X, AREA.Y, AREA.W, AREA.H);
#ifdef _WIN32
  // what windows itself says about the window with its frame
  RECT OUTER;
  if (GetWindowRect(static_cast<HWND>(SDL_GetPointerProperty(SDL_GetWindowProperties(WINDOW), SDL_PROP_WINDOW_WIN32_HWND_POINTER,
                                                             nullptr)), &OUTER)) {
    std::printf("fepor: window outside %ld,%ld to %ld,%ld\n", OUTER.left, OUTER.top, OUTER.right, OUTER.bottom);
  }
#endif
}

} // namespace

extern "C" {

void fepor_window_plan(AuroraConfig *CONFIG) {
  if (!managed()) return;
  // 0,0 would put the client area into the corner of the screen and the title bar above it
  CONFIG->windowPosX = -1;
  CONFIG->windowPosY = -1;
#ifdef _WIN32
  Rect CLIENT = {0, 0, static_cast<int>(CONFIG->windowWidth), static_cast<int>(CONFIG->windowHeight)};
  if (!CLIENT.W || !CLIENT.H) {
    CLIENT.W = DEFAULT_WIDTH;
    CLIENT.H = DEFAULT_HEIGHT;
  }
  // SDL_GetWindowBordersSize needs a window, so this asks windows for the frame of one with SDL's style
  const HMONITOR MONITOR = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  MONITORINFO INFO = {};
  INFO.cbSize = sizeof(INFO);
  RECT OUTER = {0, 0, 0, 0};
  UINT DPI = 0;
  UINT DPI_Y = 0;
  if (!GetMonitorInfoW(MONITOR, &INFO) || FAILED(GetDpiForMonitor(MONITOR, MDT_EFFECTIVE_DPI, &DPI, &DPI_Y)) ||
      !AdjustWindowRectExForDpi(&OUTER, WS_OVERLAPPEDWINDOW, FALSE, 0, DPI)) {
    return;
  }
  Rect AREA;
  if (!test_area(AREA)) {
    AREA = {INFO.rcWork.left, INFO.rcWork.top, INFO.rcWork.right - INFO.rcWork.left, INFO.rcWork.bottom - INFO.rcWork.top};
  }
  const Frame FRAME = {-static_cast<int>(OUTER.left), -static_cast<int>(OUTER.top), static_cast<int>(OUTER.right),
                       static_cast<int>(OUTER.bottom)};
  CLIENT = centre(CLIENT, FRAME, AREA);
  CONFIG->windowWidth = CLIENT.W;
  CONFIG->windowHeight = CLIENT.H;
  CONFIG->windowPosX = CLIENT.X;
  CONFIG->windowPosY = CLIENT.Y;
#endif
}

void fepor_window_started(void) {
  if (managed()) place("start", 0, 0);
}

void fepor_window_set_size(unsigned int WIDTH, unsigned int HEIGHT) {
  if (!WIDTH || !HEIGHT) {
    WIDTH = DEFAULT_WIDTH;
    HEIGHT = DEFAULT_HEIGHT;
  }
  SDL_Window *WINDOW = aurora_get_window();
  if (!managed() || !WINDOW) {
    VISetWindowSize(WIDTH, HEIGHT);
    return;
  }
  if (VIGetWindowFullscreen()) {
    NEXT_WIDTH = static_cast<int>(WIDTH);
    NEXT_HEIGHT = static_cast<int>(HEIGHT);
    return;
  }
  SDL_RestoreWindow(WINDOW);
  place("resized", static_cast<int>(WIDTH), static_cast<int>(HEIGHT));
}

int fepor_window_minimized(void) {
  SDL_Window *WINDOW = aurora_get_window();
  return WINDOW && (SDL_GetWindowFlags(WINDOW) & SDL_WINDOW_MINIMIZED) ? 1 : 0;
}

void fepor_window_event(const SDL_Event *EVENT) {
  if (!managed()) return;
  switch (EVENT->type) {
  case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
  case SDL_EVENT_DISPLAY_REMOVED:
  case SDL_EVENT_DISPLAY_USABLE_BOUNDS_CHANGED: {
    SDL_Window *WINDOW = aurora_get_window();
    Rect CLIENT;
    Frame FRAME;
    if (!WINDOW || !read_window(WINDOW, CLIENT, FRAME)) return;
    if (EVENT->type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN && NEXT_WIDTH) {
      place("left full screen", NEXT_WIDTH, NEXT_HEIGHT);
      NEXT_WIDTH = 0;
      break;
    }
    const bool MOVED = PLACED && (CLIENT.X != PLACED_X || CLIENT.Y != PLACED_Y);
    // a window the player moved stays there while its title bar can be reached
    if (MOVED && title_reachable(CLIENT, FRAME, usable_areas())) return;
    place(EVENT->type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN ? "left full screen" : "display changed", 0, 0);
    break;
  }
  case SDL_EVENT_WINDOW_EXPOSED:
    // x11 has no frame to read until the window manager drew one
    if (!PLACED) place("start", 0, 0);
    break;
  default:
    break;
  }
}

} // extern "C"
