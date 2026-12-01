#pragma once

#include <array>
#include <mee/utils/vector.hpp>

class InputState{
    std::array<bool, 512> prev;
    std::array<bool, 512> curr;
    std::array<bool, 8> prevMouse;
    std::array<bool, 8> currMouse;
public:
    void fill();
    void updateCameraPos(Vector2f pos);

    bool isKeyDown(int k);
    bool isKeyUp(int k);
    bool isKeyPressed(int k);
    bool isKeyReleased(int k);

    bool prevKey(int k);

    Vector2f getMousePos();
    bool isMouseKeyDown(int k);
    bool isMouseKeyUp(int k);
    bool isMouseKeyPressed(int k);
    bool isMouseKeyReleased(int k);
};
