#ifndef SHADER_UTILS_H
#define SHADER_UTILS_H

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <glad/glad.h>

namespace shader_utils
{
    const std::string defaultVertexShader = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

uniform mat4 uMVP;

out vec3 vColor;
out vec3 vLocal;

void main()
{
    gl_Position = uMVP * vec4(aPos, 1.0);
    vColor = aColor;
    vLocal = aPos;
}
)";

    const std::string defaultFragmentShader = R"(
#version 330 core
in vec3 vColor;
in vec3 vLocal;

uniform int uRenderMode;   // 0 = solid color, 1 = procedural pattern, 2 = vertex color
uniform int uPatternType;  // 0 = checker, 1 = diagonal, 2 = horizontal, 3 = vertical
uniform vec3 uColor;

out vec4 FragColor;

float checkerPattern(vec3 p)
{
    float k = 5.0;
    int sum = int(p.x * k) + int(p.y * k) + int(p.z * k);
    int parity = sum - (sum / 2 * 2);
    if (parity == 0)
    {
        return 1.0;
    }
    return 0.0;
}

float diagonalPattern(vec3 p)
{
    float t = (p.x + p.y * 1.2 + p.z) * 7.0;
    return step(0.5, fract(t));
}

float horizontalPattern(vec3 p)
{
    float t = (p.y + 0.5) * 12.0;
    return step(0.5, fract(t));
}

float verticalPattern(vec3 p)
{
    float t = (p.x + 0.5) * 12.0;
    return step(0.5, fract(t));
}

void main()
{
    if (uRenderMode == 2)
    {
        FragColor = vec4(vColor, 1.0);
        return;
    }

    if (uRenderMode == 1)
    {
        float mask = 0.0;
        if (uPatternType == 0)
        {
            mask = checkerPattern(vLocal);
            vec3 c1 = vec3(0.8, 0.8, 0.0);
            vec3 c2 = vec3(0.5, 0.0, 0.0);
            vec3 finalColor = mix(c2, c1, mask);
            FragColor = vec4(finalColor, 1.0);
            return;
        }
        else if (uPatternType == 1)
        {
            mask = diagonalPattern(vLocal);
        }
        else if (uPatternType == 2)
        {
            mask = horizontalPattern(vLocal);
        }
        else
        {
            mask = verticalPattern(vLocal);
        }

        vec3 dark = uColor * 0.25;
        vec3 light = uColor;
        vec3 finalColor = mix(dark, light, mask);
        FragColor = vec4(finalColor, 1.0);
        return;
    }

    FragColor = vec4(uColor, 1.0);
}
)";

    inline std::string readTextFile(const std::string& filePath)
    {
        std::ifstream file(filePath);
        if (!file.is_open())
        {
            std::cout << "Failed to open file: " << filePath << std::endl;
            return "";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    inline GLuint compileShader(GLenum shaderType, const char* source)
    {
        GLuint shader = glCreateShader(shaderType);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        int success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
            std::cout << "Shader compilation failed: " << infoLog << std::endl;
        }

        return shader;
    }

    inline GLuint createShaderProgram(const char* vertexSource, const char* fragmentSource)
    {
        GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
        GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

        GLuint program = glCreateProgram();
        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);
        glLinkProgram(program);

        int success = 0;
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetProgramInfoLog(program, sizeof(infoLog), nullptr, infoLog);
            std::cout << "Program link failed: " << infoLog << std::endl;
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return program;
    }
}

#endif
