#ifndef SCENE_LAYOUT_H
#define SCENE_LAYOUT_H

#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace scene_layout
{
    enum class RenderMode : int
    {
        Solid = 0,
        Pattern = 1,
        VertexColor = 2
    };

    enum class PatternType : int
    {
        Checker = 0,
        Diagonal = 1,
        Horizontal = 2,
        Vertical = 3
    };

    struct RenderItem
    {
        GLuint vao;
        GLenum primitive;
        int vertexCount;
        glm::mat4 model;
        RenderMode renderMode;
        PatternType patternType;
        float r;
        float g;
        float b;
    };

    inline std::vector<RenderItem> createSceneItems(GLuint pentagonVao, int pentagonVertexCount, GLuint cubeVao, GLuint squareVao)
    {
        return {
            { pentagonVao, GL_TRIANGLE_FAN, pentagonVertexCount, glm::translate(glm::mat4(1.0f), glm::vec3(-6.2f, 2.6f, 0.0f)), RenderMode::Solid, PatternType::Checker, 0.95f, 0.45f, 0.2f },
            { cubeVao, GL_TRIANGLES, 36, glm::translate(glm::mat4(1.0f), glm::vec3(-2.2f, 2.3f, 0.0f)) * glm::rotate(glm::mat4(1.0f), 0.6f, glm::vec3(0.0f, 1.0f, 0.0f)) * glm::rotate(glm::mat4(1.0f), 0.4f, glm::vec3(1.0f, 0.0f, 0.0f)), RenderMode::Solid, PatternType::Checker, 0.25f, 0.9f, 0.45f },
            { squareVao, GL_TRIANGLES, 6, glm::translate(glm::mat4(1.0f), glm::vec3(1.5f, 2.5f, 0.0f)), RenderMode::Pattern, PatternType::Vertical, 0.2f, 0.6f, 1.0f },
            { cubeVao, GL_TRIANGLES, 36, glm::translate(glm::mat4(1.0f), glm::vec3(-4.8f, -0.2f, 0.0f)), RenderMode::Pattern, PatternType::Checker, 0.95f, 0.95f, 0.95f },
            { cubeVao, GL_TRIANGLES, 36, glm::translate(glm::mat4(1.0f), glm::vec3(-1.6f, -0.2f, 0.0f)), RenderMode::Pattern, PatternType::Diagonal, 0.95f, 0.45f, 0.75f },
            { cubeVao, GL_TRIANGLES, 36, glm::translate(glm::mat4(1.0f), glm::vec3(1.6f, -0.2f, 0.0f)), RenderMode::Pattern, PatternType::Horizontal, 0.35f, 0.95f, 0.45f }
        };
    }

    inline glm::mat4 createColoredCubeModel()
    {
        return glm::translate(glm::mat4(1.0f), glm::vec3(5.2f, -0.1f, 0.0f)) * glm::rotate(glm::mat4(1.0f), 0.5f, glm::vec3(0.0f, 1.0f, 0.0f));
    }
}

#endif
