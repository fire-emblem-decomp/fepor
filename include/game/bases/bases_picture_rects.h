// the sizes of the pictures of bases_pictures.h as rects, set by BasesRectsInit. the comment behind one says what is drawn with it
#ifndef GAME_BASES_PICTURE_RECTS_H
#define GAME_BASES_PICTURE_RECTS_H

#include "game/rect16.h"

PORT_C_BEGIN
// an older sheet that had its parts in one picture. the panel of the bag still goes by it
extern Rect16 lbl_80375E60;
extern Rect16 lbl_80375E68;
extern Rect16 RECT_BAG_BAR_TOP; // bag bar top
extern Rect16 lbl_80375E78;
// the parchments behind the prompts
extern Rect16 RECT_LARGE_PROMPT; // large prompt
extern Rect16 RECT_SMALL_PROMPT; // small prompt
extern Rect16 lbl_80375E90;
extern Rect16 RECT_AMOUNT_BOX; // amount box
// the older sheet again
extern Rect16 lbl_80375EA0;
extern Rect16 lbl_80375EA8;
extern Rect16 lbl_80375EB0;
extern Rect16 lbl_80375EB8;
extern Rect16 RECT_BAG_BAR_LEFT; // bag bar left
extern Rect16 RECT_BAG_BAR_MIDDLE; // bag bar middle
extern Rect16 RECT_BAG_BAR_RIGHT; // bag bar right
extern Rect16 RECT_BAG_LINE; // bag line
// the frames, each from its lower left corner on as in FramePart
extern Rect16 RECT_GOLD_BOTTOM_LEFT; // gold bottom left
extern Rect16 RECT_GOLD_TOP_LEFT; // gold top left
extern Rect16 RECT_GOLD_LEFT; // gold left
extern Rect16 RECT_GOLD_RIGHT; // gold right
extern Rect16 RECT_GOLD_TOP; // gold top
extern Rect16 RECT_GOLD_BOTTOM_RIGHT; // gold bottom right
extern Rect16 RECT_GOLD_TOP_RIGHT; // gold top right
extern Rect16 RECT_TWISTED_BOTTOM_LEFT; // twisted bottom left
extern Rect16 RECT_TWISTED_TOP_LEFT; // twisted top left
extern Rect16 RECT_TWISTED_LEFT; // twisted left
extern Rect16 RECT_TWISTED_RIGHT; // twisted right
extern Rect16 RECT_TWISTED_TOP; // twisted top
extern Rect16 RECT_TWISTED_BOTTOM; // twisted bottom
extern Rect16 RECT_TWISTED_BOTTOM_RIGHT; // twisted bottom right
extern Rect16 RECT_TWISTED_TOP_RIGHT; // twisted top right
extern Rect16 RECT_BRONZE_BOTTOM_LEFT; // bronze bottom left
extern Rect16 RECT_BRONZE_TOP_LEFT; // bronze top left
extern Rect16 RECT_BRONZE_LEFT; // bronze left
extern Rect16 RECT_BRONZE_RIGHT; // bronze right
extern Rect16 RECT_BRONZE_TOP; // bronze top
extern Rect16 RECT_BRONZE_BOTTOM; // bronze bottom
extern Rect16 RECT_BRONZE_BOTTOM_RIGHT; // bronze bottom right
extern Rect16 RECT_BRONZE_TOP_RIGHT; // bronze top right
// the ends of the title strips and the thin line
extern Rect16 RECT_TITLE_END; // title end
extern Rect16 lbl_80375FA0;
extern Rect16 RECT_THIN_LINE; // thin line
// the grey frame, not used
extern Rect16 lbl_80375FB0;
extern Rect16 lbl_80375FB8;
extern Rect16 lbl_80375FC0;
extern Rect16 lbl_80375FC8;
extern Rect16 lbl_80375FD0;
extern Rect16 lbl_80375FD8;
extern Rect16 lbl_80375FE0;
// more frames
extern Rect16 RECT_THIN_BOTTOM_LEFT; // thin bottom left
extern Rect16 RECT_THIN_TOP_LEFT; // thin top left
extern Rect16 RECT_THIN_LEFT; // thin left
extern Rect16 RECT_THIN_RIGHT; // thin right
extern Rect16 RECT_THIN_TOP; // thin top
extern Rect16 RECT_THIN_BOTTOM; // thin bottom
extern Rect16 RECT_THIN_BOTTOM_RIGHT; // thin bottom right
extern Rect16 RECT_THIN_TOP_RIGHT; // thin top right
extern Rect16 RECT_KNOTTED_BOTTOM_LEFT; // knotted bottom left
extern Rect16 RECT_KNOTTED_TOP_LEFT; // knotted top left
extern Rect16 RECT_KNOTTED_LEFT; // knotted left
extern Rect16 RECT_KNOTTED_RIGHT; // knotted right
extern Rect16 RECT_KNOTTED_TOP; // knotted top
extern Rect16 RECT_KNOTTED_BOTTOM; // knotted bottom
extern Rect16 RECT_KNOTTED_BOTTOM_RIGHT; // knotted bottom right
extern Rect16 RECT_KNOTTED_TOP_RIGHT; // knotted top right
extern Rect16 RECT_KNOTTED_GREY_BOTTOM_LEFT; // knotted grey bottom left
extern Rect16 RECT_KNOTTED_GREY_TOP_LEFT; // knotted grey top left
extern Rect16 RECT_KNOTTED_GREY_LEFT; // knotted grey left
extern Rect16 RECT_KNOTTED_GREY_RIGHT; // knotted grey right
extern Rect16 RECT_KNOTTED_GREY_TOP; // knotted grey top
extern Rect16 RECT_KNOTTED_GREY_BOTTOM; // knotted grey bottom
extern Rect16 RECT_KNOTTED_GREY_BOTTOM_RIGHT; // knotted grey bottom right
extern Rect16 RECT_KNOTTED_GREY_TOP_RIGHT; // knotted grey top right
extern Rect16 RECT_LEAF_BOTTOM_LEFT; // leaf bottom left
extern Rect16 RECT_LEAF_TOP_LEFT; // leaf top left
extern Rect16 RECT_LEAF_LEFT; // leaf left
extern Rect16 RECT_LEAF_RIGHT; // leaf right
extern Rect16 RECT_LEAF_TOP; // leaf top
extern Rect16 RECT_LEAF_BOTTOM; // leaf bottom
extern Rect16 RECT_LEAF_BOTTOM_RIGHT; // leaf bottom right
extern Rect16 RECT_LEAF_TOP_RIGHT; // leaf top right
extern Rect16 RECT_ORNATE_BOTTOM_LEFT; // ornate bottom left
extern Rect16 RECT_ORNATE_TOP_LEFT; // ornate top left
extern Rect16 RECT_ORNATE_LEFT; // ornate left
extern Rect16 RECT_ORNATE_RIGHT; // ornate right
extern Rect16 RECT_ORNATE_TOP; // ornate top
extern Rect16 RECT_ORNATE_BOTTOM; // ornate bottom
extern Rect16 RECT_ORNATE_BOTTOM_RIGHT; // ornate bottom right
extern Rect16 RECT_ORNATE_TOP_RIGHT; // ornate top right
extern Rect16 RECT_ORNATE_MIDDLE; // ornate middle
extern Rect16 RECT_GREY_TILES_BOTTOM_LEFT; // grey tiles bottom left
extern Rect16 RECT_GREY_TILES_TOP_LEFT; // grey tiles top left
extern Rect16 RECT_GREY_TILES_LEFT; // grey tiles left
extern Rect16 RECT_GREY_TILES_RIGHT; // grey tiles right
extern Rect16 RECT_GREY_TILES_TOP; // grey tiles top
extern Rect16 RECT_GREY_TILES_BOTTOM; // grey tiles bottom
extern Rect16 RECT_GREY_TILES_BOTTOM_RIGHT; // grey tiles bottom right
extern Rect16 RECT_GREY_TILES_TOP_RIGHT; // grey tiles top right
extern Rect16 RECT_GREY_TILES_MIDDLE; // grey tiles middle
extern Rect16 RECT_GREEN_TILES_BOTTOM_LEFT; // green tiles bottom left
extern Rect16 RECT_GREEN_TILES_TOP_LEFT; // green tiles top left
extern Rect16 RECT_GREEN_TILES_LEFT; // green tiles left
extern Rect16 RECT_GREEN_TILES_RIGHT; // green tiles right
extern Rect16 RECT_GREEN_TILES_TOP; // green tiles top
extern Rect16 RECT_GREEN_TILES_BOTTOM; // green tiles bottom
extern Rect16 RECT_GREEN_TILES_BOTTOM_RIGHT; // green tiles bottom right
extern Rect16 RECT_GREEN_TILES_TOP_RIGHT; // green tiles top right
extern Rect16 RECT_GREEN_TILES_MIDDLE; // green tiles middle
// plates and other single pictures
extern Rect16 RECT_DIVIDER; // divider
extern Rect16 RECT_BONUS_EXP_BOX; // bonus exp box
extern Rect16 RECT_MODEL_LEFT_PLATE; // model left plate
extern Rect16 RECT_MODEL_RIGHT_PLATE; // model right plate
extern Rect16 RECT_WEAPON_PLATE; // weapon plate
extern Rect16 lbl_803761E8;
extern Rect16 lbl_803761F0;
extern Rect16 lbl_803761F8;
extern Rect16 lbl_80376200;
extern Rect16 RECT_PRICE_PLATE; // price plate
extern Rect16 lbl_80376210;
extern Rect16 lbl_80376218;
extern Rect16 lbl_80376220;
extern Rect16 lbl_80376228;
extern Rect16 lbl_80376230;
extern Rect16 lbl_80376238;
extern Rect16 RECT_TITLE_BAND; // title band
extern Rect16 RECT_DIGIT_0; // digit 0
extern Rect16 RECT_ARROW; // arrow
// the scroll bars
extern Rect16 RECT_KNOB_TOP; // knob top
extern Rect16 RECT_KNOB_MIDDLE; // knob middle
extern Rect16 RECT_KNOB_BOTTOM; // knob bottom
extern Rect16 RECT_GROOVE_TOP; // groove top
extern Rect16 RECT_GROOVE_MIDDLE; // groove middle
extern Rect16 RECT_GROOVE_BOTTOM; // groove bottom
// plates, backgrounds and buttons
extern Rect16 lbl_80376288;
extern Rect16 RECT_BROWN_LEFT; // brown left
extern Rect16 RECT_BROWN_RIGHT; // brown right
extern Rect16 lbl_803762A0;
extern Rect16 lbl_803762A8;
extern Rect16 RECT_KNOTTED_BACKGROUND; // knotted background
extern Rect16 RECT_COUNT_PLATE; // count plate
extern Rect16 RECT_PILLAR; // pillar
extern Rect16 RECT_ENTRY_LIT; // entry lit
extern Rect16 RECT_ENTRY; // entry
extern Rect16 RECT_LEAF_BACKGROUND; // leaf background
extern Rect16 RECT_END_BUTTON; // end button
extern Rect16 RECT_KEYBOARD_WORD; // keyboard word
extern Rect16 RECT_BLUE_BACKGROUND; // blue background
extern Rect16 RECT_STAR; // star
extern Rect16 RECT_DARK_BACKGROUND; // dark background
extern Rect16 RECT_LINE_BOX; // line box
extern Rect16 RECT_DEFAULT_BUTTON; // default button
extern Rect16 RECT_OK_BUTTON; // ok button
extern Rect16 RECT_COLOR_BAR; // color bar
extern Rect16 RECT_OWNER_PLATE; // owner plate
extern Rect16 RECT_DARK_BLUE_BACKGROUND; // dark blue background
extern Rect16 RECT_BRACE_LEFT; // brace left
extern Rect16 RECT_BRACE_MIDDLE; // brace middle
extern Rect16 RECT_BRACE_RIGHT; // brace right
extern Rect16 RECT_REPORT_BOARD; // report board
// the pictures of the titles
extern Rect16 RECT_TITLE_TALL_PLATE; // title tall plate
extern Rect16 RECT_TITLE_PLATE; // title plate
extern Rect16 RECT_TITLE_NAME; // title name
PORT_C_END

#endif
