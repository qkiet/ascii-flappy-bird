
#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <ncurses.h>
#include <fstream>
#include <vector>
#include <memory>


#define FRAME_RATE_HZ 30
#define MAX_Y 40
#define MAX_X 70


std::ofstream log_file("debug.log");

struct Sprite {
    int horizontal_length;
    int vertical_length;
    std::string sprite_buffer;
};

// This rotation imply clockwise direction
enum ImageRotation {
    ROTATION_NONE,
    ROTATION_90_DEGREE,
    ROTATION_180_DEGREE,
    ROTATION_270_DEGREE,
};


enum GameObjectType {
    PLAYER,
    OBSTACLE,
};

struct GameObject {
    GameObjectType type;
    Sprite sprite;
    float pos_row;
    float pos_col;
    float velocity_row_per_tick;
    float velocity_col_per_tick;
    float accelerate_row_per_tick;
    float accelerate_col_per_tick;
};


struct GameState {
    std::vector<std::unique_ptr<GameObject> > objects;
};



bool is_game_object_out_of_bound(const GameObject object, int max_row, int max_col) {
    bool out_of_bound_col = (object.pos_col > (float) max_col) || (object.pos_col + (float) (object.sprite.horizontal_length) <= 0);
    bool out_of_bound_row = (object.pos_row > max_row) || (object.pos_row + (float) (object.sprite.vertical_length) <= 0);
    return out_of_bound_col || out_of_bound_row;
}


void render_sprite(const Sprite &sprite, int pos_row, int pos_col, int max_row, int max_col) {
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

void update_position(GameObject &object) {
    object.velocity_col_per_tick += object.accelerate_col_per_tick;
    object.velocity_row_per_tick += object.accelerate_row_per_tick;
    object.pos_col += object.velocity_col_per_tick;
    object.pos_row += object.velocity_row_per_tick;
}

void read_sprite_from_file(const std::string filename, Sprite &out_sprite) {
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

bool is_ticked(const std::chrono::system_clock::time_point last_tick_ts) {
    static const auto time_between_tick_milisecond = 1000 / FRAME_RATE_HZ;
    const auto current_ts = std::chrono::high_resolution_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(current_ts - last_tick_ts) < std::chrono::milliseconds(time_between_tick_milisecond)) {
        return false;
    }
    return true;
}


bool two_game_object_collide(const GameObject &object1, const GameObject &object2) {
    // It's simply a check whether 2 rectangles overlap
    bool col_collide;
    if (object1.pos_col < object2.pos_col) {
        col_collide = object1.pos_col + object1.sprite.horizontal_length > object2.pos_col;
    } else {
        col_collide = object2.pos_col + object2.sprite.horizontal_length > object1.pos_col;
    }
    bool row_collide;
    if (object1.pos_row < object2.pos_row) {
        row_collide = object1.pos_row + object1.sprite.vertical_length > object2.pos_row;
    } else {
        row_collide = object2.pos_row + object2.sprite.vertical_length > object1.pos_row;
    }
    if (col_collide && row_collide) {
        log_file << "object1.pos_col=" << object1.pos_col << "; object1.pos_row=" << object1.pos_row << "; object1.sprite.horizontal_length=" << object1.sprite.horizontal_length << "; object1.sprite.vertical_length" << object1.sprite.vertical_length << std::endl;
        log_file << "object2.pos_col=" << object2.pos_col << "; object2.pos_row=" << object2.pos_row << "; object2.sprite.horizontal_length=" << object2.sprite.horizontal_length << "; object2.sprite.vertical_length" << object2.sprite.vertical_length << std::endl;
    }
    return col_collide && row_collide;
}


int main() {
    std::unique_ptr<GameObject> bird_object = std::make_unique<GameObject>();
    std::unique_ptr<GameObject> pipe_ojbect = std::make_unique<GameObject>();
    read_sprite_from_file("images/bird_image.txt", bird_object->sprite);
    read_sprite_from_file("images/pipe.txt", pipe_ojbect->sprite);
    bird_object->type = PLAYER;
    bird_object->pos_col = 3;
    bird_object->pos_row = 3;
    bird_object->velocity_col_per_tick = 0.5;
    bird_object->velocity_row_per_tick = 0;
    bird_object->accelerate_row_per_tick = 0.05;
    bird_object->accelerate_col_per_tick = 0;
    pipe_ojbect->type = OBSTACLE;
    pipe_ojbect->pos_col = 70;
    pipe_ojbect->pos_row = 20;
    GameState global_state;
    global_state.objects.push_back(std::move(bird_object));
    global_state.objects.push_back(std::move(pipe_ojbect));
    bool is_game_stopped = false;
    int player_object_index = 0;
    initscr();
    cbreak();
    curs_set(0);
    move(0,0);
    printw("Press any button to continue...");
    getch();
    int microsecPerFrame = 1000000 / FRAME_RATE_HZ;
    int index = 0;
    int max_row, max_col;
    getmaxyx(stdscr, max_row, max_col);
    auto last_tick_ts = std::chrono::high_resolution_clock::now();
    for (;;) {
        if (is_game_stopped) {
            continue;
        }
        if (!is_ticked(last_tick_ts)) {
            continue;
        }
        bool want_to_jump = false;
        timeout(0);
        int c = getch();
        switch (c)
        {
           case ' ':
              want_to_jump = true;
              break;
           default:
              break;
        }
        last_tick_ts = std::chrono::high_resolution_clock::now();
        clear();
        std::vector<std::vector<std::unique_ptr<GameObject> >::const_iterator > delete_its;
        for (auto it = global_state.objects.begin(); it != global_state.objects.end(); it++) {
            if (is_game_object_out_of_bound(**it, max_row, max_col)) {
                log_file << "out of bound! " << std::endl;
                delete_its.push_back(it);
                continue;
            }
            if (((**it).type == GameObjectType::PLAYER) && (want_to_jump)) {
                log_file << "Jump! " << std::endl;
                (**it).velocity_row_per_tick = -1.0;
            }
            update_position(**it);
            render_sprite((**it).sprite, (int) (**it).pos_row, (int) (**it).pos_col, max_row, max_col);
            if ((**it).type == GameObjectType::PLAYER) {
                for (const auto &obj: global_state.objects) {
                    if (obj == *it) {
                        continue;
                    }
                    if (obj->type == GameObjectType::OBSTACLE) {
                        if (two_game_object_collide(**it, *obj)) {
                            log_file << "Game over! " << std::endl;
                            is_game_stopped = true;
                            move(0, 0);
                            printw("Game Over!");
                        }
                    }
                }
            }
        }
        for (auto it: delete_its) {
            global_state.objects.erase(it);
        }
        refresh();
    }
}
