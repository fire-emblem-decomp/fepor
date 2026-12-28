// the routes the pens draw on the world map (gmap_record.h)
#ifndef GAME_GMAP_ROUTES_H
#define GAME_GMAP_ROUTES_H

// after the last segment
#define ROUTE_END 0x8000
// the pen stops here, the next one goes on from another place
#define ROUTE_BREAK 4
// the dots are spread with Ease, evenly as without it
#define ROUTE_EASED 2
// the head stays when the pen has gone on
#define ROUTE_KEEPS_HEAD 8
#define ROUTE_DASHED 0x10

typedef struct RouteSegment802A29E0 {
  u16 FLAGS;
  // x and y of the place before the segment, of its two ends and of the place after it
  s16 PLACES[8];
  // how many dots it is made of
  u8 DOTS;
  u8 TICKS;
  u8 COLOR;
  // of the line, 100 for 4 pixels
  u8 WIDTH;
} RouteSegment802A29E0;

// the route of RID_GMAP_30, two filler bytes keep the next object aligned
typedef struct RouteList802A3A00 {
  RouteSegment802A29E0 SEGMENTS[3];
  u16 PAD;
} RouteList802A3A00;

PORT_C_BEGIN
extern RouteSegment802A29E0 lbl_802A29E0[14];
extern RouteSegment802A29E0 lbl_802A2B14[11];
extern RouteSegment802A29E0 lbl_802A2C14[46];
extern RouteSegment802A29E0 lbl_802A3008[9];
extern RouteSegment802A29E0 lbl_802A30DC[37];
extern RouteSegment802A29E0 lbl_802A340C[19];
extern RouteSegment802A29E0 lbl_802A35BC[5];
extern RouteSegment802A29E0 lbl_802A362C[3];
extern RouteSegment802A29E0 lbl_802A3670[5];
extern RouteSegment802A29E0 lbl_802A36E0[8];
extern RouteSegment802A29E0 lbl_802A3790[5];
extern RouteSegment802A29E0 lbl_802A3800[7];
extern RouteSegment802A29E0 lbl_802A389C[5];
extern RouteSegment802A29E0 lbl_802A390C[5];
extern RouteSegment802A29E0 lbl_802A397C[6];
extern RouteList802A3A00 GMAP_30_ROUTE;
PORT_C_END
#endif
