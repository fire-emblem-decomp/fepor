#ifndef FEPOR_PORT_WINDOW_FIT_HPP
#define FEPOR_PORT_WINDOW_FIT_HPP

#include <algorithm>
#include <vector>

// where the game's window goes, without a system call, so a test can check it against any display
namespace fepor_window {

struct Rect {
  int X, Y, W, H;
};
// what the system draws around the client area
struct Frame {
  int LEFT, TOP, RIGHT, BOTTOM;
};

// CLIENT made small enough for its frame to fit into USABLE, in the same shape, and then moved no further than it has to
inline Rect fit(Rect CLIENT, const Frame &FRAME, const Rect &USABLE) {
  const int ROOM_W = std::max(1, USABLE.W - FRAME.LEFT - FRAME.RIGHT);
  const int ROOM_H = std::max(1, USABLE.H - FRAME.TOP - FRAME.BOTTOM);
  if (CLIENT.W > ROOM_W || CLIENT.H > ROOM_H) {
    const long long BY_WIDTH = static_cast<long long>(ROOM_W) * CLIENT.H;
    const long long BY_HEIGHT = static_cast<long long>(ROOM_H) * CLIENT.W;
    if (BY_WIDTH <= BY_HEIGHT) {
      CLIENT.H = std::max(1, static_cast<int>(BY_WIDTH / CLIENT.W));
      CLIENT.W = ROOM_W;
    } else {
      CLIENT.W = std::max(1, static_cast<int>(BY_HEIGHT / CLIENT.H));
      CLIENT.H = ROOM_H;
    }
  }
  CLIENT.X = std::clamp(CLIENT.X, USABLE.X + FRAME.LEFT, USABLE.X + FRAME.LEFT + ROOM_W - CLIENT.W);
  CLIENT.Y = std::clamp(CLIENT.Y, USABLE.Y + FRAME.TOP, USABLE.Y + FRAME.TOP + ROOM_H - CLIENT.H);
  return CLIENT;
}

// the same with the window in the middle of USABLE
inline Rect centre(Rect CLIENT, const Frame &FRAME, const Rect &USABLE) {
  CLIENT = fit(CLIENT, FRAME, USABLE);
  CLIENT.X = USABLE.X + (USABLE.W - CLIENT.W - FRAME.LEFT - FRAME.RIGHT) / 2 + FRAME.LEFT;
  CLIENT.Y = USABLE.Y + (USABLE.H - CLIENT.H - FRAME.TOP - FRAME.BOTTOM) / 2 + FRAME.TOP;
  return CLIENT;
}

// whether enough of the title bar is on one of the displays to drag the window by it. a frame without a title bar has none
// to reach
inline bool title_reachable(const Rect &CLIENT, const Frame &FRAME, const std::vector<Rect> &DISPLAYS) {
  if (FRAME.TOP <= 0) return true;
  // the buttons at the right end take about four times the bar's height
  const int LEFT = CLIENT.X;
  const int RIGHT = CLIENT.X + std::max(CLIENT.W - 4 * FRAME.TOP, 1);
  for (const Rect &AREA : DISPLAYS) {
    const int WIDE = std::min(RIGHT, AREA.X + AREA.W) - std::max(LEFT, AREA.X);
    const int HIGH = std::min(CLIENT.Y, AREA.Y + AREA.H) - std::max(CLIENT.Y - FRAME.TOP, AREA.Y);
    if (WIDE >= 2 * FRAME.TOP && HIGH * 2 >= FRAME.TOP) return true;
  }
  return false;
}

} // namespace fepor_window

#endif
