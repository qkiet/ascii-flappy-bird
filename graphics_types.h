#ifndef GRAPHIC_TYPES_H
#define GRAPHIC_TYPES_H
#include <string>
#include <memory>
#include <vector>

namespace graphics {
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
}


#endif
