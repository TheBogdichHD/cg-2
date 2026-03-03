#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <geometry_data.h>
#include <input_controller.h>
#include <mesh_utils.h>
#include <scene_layout.h>
#include <shader_utils.h>
#include <window_utils.h>

using namespace std;

constexpr int WINDOW_WIDTH = 1200;
constexpr int WINDOW_HEIGHT = 800;
constexpr float FOV_DEGREES = 45.0f;
constexpr float NEAR_PLANE = 0.1f;
constexpr float FAR_PLANE = 100.0f;
constexpr float CAMERA_Z = -14.0f;
constexpr float CLEAR_R = 0.08f;
constexpr float CLEAR_G = 0.08f;
constexpr float CLEAR_B = 0.1f;
constexpr float CLEAR_A = 1.0f;

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    (void)window;
    glViewport(0, 0, width, height);
}

void runRenderLoop(
    GLFWwindow* window,
    GLuint shaderProgram,
    const vector<scene_layout::RenderItem>& sceneItems,
    const glm::mat4& coloredCubeModel,
    GLuint coloredCubeVao,
    GLint locMVP,
    GLint locRenderMode,
    GLint locPatternType,
    GLint locColor,
    input_controller::AppState& appState
)
{
    float lastFrame = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(window))
    {
        const float currentFrame = static_cast<float>(glfwGetTime());
        const float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        input_controller::processInput(window, deltaTime, appState);

        int fbWidth = 1;
        int fbHeight = 1;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        const float aspect = static_cast<float>(fbWidth) / static_cast<float>(fbHeight > 0 ? fbHeight : 1);

        glClearColor(CLEAR_R, CLEAR_G, CLEAR_B, CLEAR_A);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 projection = glm::perspective(glm::radians(FOV_DEGREES), aspect, NEAR_PLANE, FAR_PLANE);
        glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, CAMERA_Z));
        glm::mat4 userTransform =
            glm::translate(glm::mat4(1.0f), glm::vec3(appState.moveX, appState.moveY, appState.moveZ)) *
            glm::rotate(glm::mat4(1.0f), appState.rotY, glm::vec3(0.0f, 1.0f, 0.0f)) *
            glm::rotate(glm::mat4(1.0f), appState.rotX, glm::vec3(1.0f, 0.0f, 0.0f)) *
            glm::rotate(glm::mat4(1.0f), appState.rotZ, glm::vec3(0.0f, 0.0f, 1.0f)) *
            glm::scale(glm::mat4(1.0f), glm::vec3(appState.scale));

        glUseProgram(shaderProgram);

        for (const scene_layout::RenderItem& item : sceneItems)
        {
            glm::mat4 mvp = projection * view * userTransform * item.model;
            glUniformMatrix4fv(locMVP, 1, GL_FALSE, glm::value_ptr(mvp));
            glUniform1i(locRenderMode, static_cast<int>(item.renderMode));
            glUniform1i(locPatternType, static_cast<int>(item.patternType));
            glUniform3f(locColor, item.r, item.g, item.b);

            glBindVertexArray(item.vao);
            glDrawArrays(item.primitive, 0, item.vertexCount);
            glBindVertexArray(0);
        }

        glm::mat4 coloredMVP = projection * view * userTransform * coloredCubeModel;
        glUniformMatrix4fv(locMVP, 1, GL_FALSE, glm::value_ptr(coloredMVP));
        glUniform1i(locRenderMode, static_cast<int>(scene_layout::RenderMode::VertexColor));
        glUniform1i(locPatternType, static_cast<int>(scene_layout::PatternType::Checker));
        glUniform3f(locColor, 1.0f, 1.0f, 1.0f);

        glBindVertexArray(coloredCubeVao);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

int main()
{
    GLFWwindow* window = window_utils::createWindowAndInitOpenGL(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        "OpenGL Tasks",
        framebuffer_size_callback
    );
    if (window == nullptr)
    {
        return -1;
    }

    string vertexShaderCode = shader_utils::readTextFile("shaders/basic.vert");
    string fragmentShaderCode = shader_utils::readTextFile("shaders/basic.frag");
    
    if (vertexShaderCode.empty())
    {
        std::cout << "Using bundled vertex shader..." << std::endl;
        vertexShaderCode = shader_utils::defaultVertexShader;
    }
    if (fragmentShaderCode.empty())
    {
        std::cout << "Using bundled fragment shader..." << std::endl;
        fragmentShaderCode = shader_utils::defaultFragmentShader;
    }

    GLuint shaderProgram = shader_utils::createShaderProgram(vertexShaderCode.c_str(), fragmentShaderCode.c_str());

    vector<float> pentagonVertices = geometry::createPentagonVertices();

    mesh_utils::Mesh cubeMesh = mesh_utils::createPositionOnlyMesh(
        geometry::cubeVertices.data(),
        geometry::cubeVertices.size() * sizeof(float)
    );

    mesh_utils::Mesh squareMesh = mesh_utils::createPositionOnlyMesh(
        geometry::squareVertices.data(),
        geometry::squareVertices.size() * sizeof(float)
    );

    mesh_utils::Mesh pentagonMesh = mesh_utils::createPositionOnlyMesh(
        pentagonVertices.data(),
        pentagonVertices.size() * sizeof(float)
    );

    mesh_utils::IndexedMesh coloredCubeMesh = mesh_utils::createIndexedPositionColorMesh(
        geometry::coloredCubeVertices.data(),
        geometry::coloredCubeVertices.size() * sizeof(float),
        geometry::coloredCubeIndices.data(),
        geometry::coloredCubeIndices.size() * sizeof(unsigned int)
    );

    const GLint locMVP = glGetUniformLocation(shaderProgram, "uMVP");
    const GLint locRenderMode = glGetUniformLocation(shaderProgram, "uRenderMode");
    const GLint locPatternType = glGetUniformLocation(shaderProgram, "uPatternType");
    const GLint locColor = glGetUniformLocation(shaderProgram, "uColor");

    input_controller::AppState appState;

    const vector<scene_layout::RenderItem> sceneItems = scene_layout::createSceneItems(
        pentagonMesh.vao,
        static_cast<int>(pentagonVertices.size() / 3),
        cubeMesh.vao,
        squareMesh.vao
    );

    const glm::mat4 coloredCubeModel = scene_layout::createColoredCubeModel();

    runRenderLoop(
        window,
        shaderProgram,
        sceneItems,
        coloredCubeModel,
        coloredCubeMesh.vao,
        locMVP,
        locRenderMode,
        locPatternType,
        locColor,
        appState
    );

    mesh_utils::destroyMesh(cubeMesh);
    mesh_utils::destroyMesh(squareMesh);
    mesh_utils::destroyMesh(pentagonMesh);
    mesh_utils::destroyIndexedMesh(coloredCubeMesh);

    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}