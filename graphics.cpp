#include "graphics.h"
#include <ncurses.h>

void graphics::init() {
    initscr();
    cbreak();
    curs_set(0);
}

void graphics::clear_screen() {
    clear();
}

void graphics::render_sprite(const graphics::Sprite &sprite, int pos_row, int pos_col, int max_row, int max_col) {
    int current_row = pos_row;
    int sprite_index = 0;
    for (int row = 0; row < sprite.vertical_length; row++) {
        if ((current_row < 0) || (current_row >= max_row)) {
            ++current_row;
            continue;
        }
        // pos_col can be negative, so need to make sure we move cursor to correct area
        move(current_row, std::max(pos_col, 0));
        for (int col = 0; col < sprite.horizontal_length; col++) {
            int current_col = pos_col + col;
            // @todo: This is very STUPID, gotta rework later to optimize
            if ((current_col < 0) || (current_col >= max_col)) {
                sprite_index++;
                continue;
            }
            addch(sprite.sprite_buffer[sprite_index]);
            sprite_index++;
        }
        ++current_row;
    }
}

void graphics::flush_buffer_to_screen() {
    refresh();
}
