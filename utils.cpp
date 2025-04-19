#include "utils.h"
#include <fstream>

std::ofstream game_utils::log_file("debug.log");

void game_utils::read_sprite_from_file(const std::string filename, graphics::Sprite &out_sprite) {
    std::ifstream in_file(filename);
    std::string read_str;
    out_sprite.horizontal_length = 0;
    out_sprite.vertical_length = 0;
    out_sprite.sprite_buffer = "";
    while (std::getline(in_file, read_str)) {
        if (read_str.length() > out_sprite.horizontal_length) {
            out_sprite.horizontal_length = read_str.length();
        }
        out_sprite.vertical_length++;
    }
    in_file.clear();
    in_file.seekg(0);
    while (std::getline(in_file, read_str)) {
        while (read_str.length() < out_sprite.horizontal_length) {
            read_str.append(" ");
        }
        out_sprite.sprite_buffer.append(read_str);
    }
    in_file.close();
}
