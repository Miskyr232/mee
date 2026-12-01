#include <mee/engine-resources/input-state.hpp>
#include <mee/utils/vector.hpp>
#include <raylib.h>

void InputState::fill(){
    prev = curr;
    for(int k = 0; k < 512; k++)
        curr[k] = IsKeyDown(k);
    for (int i = 0; i < 8; i++) {
        prevMouse[i] = currMouse[i];
        currMouse[i] = IsMouseButtonDown(i);
    }
}

bool InputState::isKeyDown(int k) {return curr[k];}
bool InputState::isKeyUp(int k) {return !curr[k];}
bool InputState::isKeyReleased(int k) {return !curr[k] && prev[k];}
bool InputState::isKeyPressed(int k) {return curr[k] && !prev[k];}

bool InputState::prevKey(int k) {return prev[k];}

bool InputState::isMouseKeyDown(int k) {return currMouse[k];}
bool InputState::isMouseKeyUp(int k) {return !currMouse[k];}
bool InputState::isMouseKeyReleased(int k) {return !currMouse[k] && prevMouse[k];}
bool InputState::isMouseKeyPressed(int k) {return currMouse[k] && !prevMouse[k];}

Vector2f InputState::getMousePos(){
    return GetMousePosition();
}
