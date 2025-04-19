#ifndef GRAPHICS_H
#define GRAPHICS_H
#include <string>
#include "graphics_types.h"

namespace graphics {
    void init();
    void clear_screen();
    void render_sprite(const Sprite &sprite, int pos_row, int pos_col, int max_row, int max_col);
    void flush_buffer_to_screen();
}

#endif
