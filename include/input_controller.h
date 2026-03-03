#ifndef INPUT_CONTROLLER_H
#define INPUT_CONTROLLER_H

#include <GLFW/glfw3.h>

namespace input_controller
{
    constexpr float MIN_SCALE = 0.05f;
    constexpr float MOVE_SPEED = 3.0f;
    constexpr float ROTATE_SPEED = 1.8f;
    constexpr float SCALE_SPEED = 0.8f;

    struct AppState
    {
        float moveX = 0.0f;
        float moveY = 0.0f;
        float moveZ = 0.0f;
        float rotX = 0.0f;
        float rotY = 0.0f;
        float rotZ = 0.0f;
        float scale = 1.0f;
    };

    inline void processInput(GLFWwindow* window, float deltaTime, AppState& appState)
    {
        const float moveSpeed = MOVE_SPEED * deltaTime;
        const float rotateSpeed = ROTATE_SPEED * deltaTime;
        const float scaleSpeed = SCALE_SPEED * deltaTime;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) appState.moveY += moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) appState.moveY -= moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) appState.moveX -= moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) appState.moveX += moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_COMMA) == GLFW_PRESS) appState.moveZ -= moveSpeed;
        if (glfwGetKey(window, GLFW_KEY_PERIOD) == GLFW_PRESS) appState.moveZ += moveSpeed;

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) appState.rotX -= rotateSpeed;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) appState.rotX += rotateSpeed;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) appState.rotY -= rotateSpeed;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) appState.rotY += rotateSpeed;
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) appState.rotZ += rotateSpeed;
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) appState.rotZ -= rotateSpeed;

        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) appState.scale += scaleSpeed;
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) appState.scale -= scaleSpeed;

        if (appState.scale < MIN_SCALE)
        {
            appState.scale = MIN_SCALE;
        }
    }
}

#endif
