/*
 * map_info.h
 *
 *  Created on: Aug 28, 2025
 *      Author: zanpe
 */

#ifndef INCLUDE_MAP_INFO_H_
#define INCLUDE_MAP_INFO_H_

//screen
#define screenWidth 360
#define screenHeight 240
#define texWidth 64
#define texHeight 64

//map
#define mapWidth 24
#define mapHeight 24


extern float newTime; //time of new frame
extern float oldTime; //time of old frame
extern float posX, posY;  //position of player
extern float dirX, dirY, dirZ; //direction vector
extern float planeX, planeY; //2D raycast of world

extern uint16_t pixels[57600];
extern uint8_t map[mapWidth][mapHeight];

#endif /* INCLUDE_MAP_INFO_H_ */
