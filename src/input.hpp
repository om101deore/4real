#pragma once
#include <glad/glad.h>  // keep glad before GLFW
#include <GLFW/glfw3.h>

#include <bitset>

// Keyboard state tracker.
// - on_key() is fed by the GLFW key callback.
// - begin_frame() must be called once per frame BEFORE glfwPollEvents(),
//   so the per-frame "pressed"/"released" flags only live for one frame.
class Input {
public:
    // Held down right now.
    bool is_down(int key) const;
    // Went down during this frame (fires once per physical press).
    bool was_pressed(int key) const;
    // Went up during this frame.
    bool was_released(int key) const;

    // Convenience: -1, 0 or +1. Both keys held cancel out.
    float axis(int negative_key, int positive_key) const;

    // Clears the per-frame flags. Call before glfwPollEvents().
    void begin_frame();

    // Called from the GLFW key callback.
    void on_key(int key, int action);

private:
    static constexpr int kKeyCount = GLFW_KEY_LAST + 1;
    static bool valid(int key) { return key >= 0 && key < kKeyCount; }

    std::bitset<kKeyCount> _down;
    std::bitset<kKeyCount> _pressed;
    std::bitset<kKeyCount> _released;
};
