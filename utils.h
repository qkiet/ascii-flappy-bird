#ifndef UTILS_H
#define UTILS_H
#include <string>
#include "graphics_types.h"
#include <fstream>

extern std::ofstream log_file;

extern void read_sprite_from_file(const std::string filename, Sprite &out_sprite);

#endif
