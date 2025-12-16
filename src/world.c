#include "world.h"

#define TARGET_EXTENSION 1
#include <pd_api.h>

const int ACTOR_HEIGHT = 45;
const int ACTOR_WIDTH = 30;
float ground = LCD_ROWS * .60;

const int FOV = 90;
const float HALF_FOV = FOV / 2;
const float ASPECT_RATIO = (float)LCD_ROWS / (float)LCD_COLUMNS;