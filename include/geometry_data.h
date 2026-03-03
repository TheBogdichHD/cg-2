#ifndef GEOMETRY_DATA_H
#define GEOMETRY_DATA_H

#include <array>
#include <cmath>
#include <vector>

namespace geometry
{
    inline constexpr std::array<float, 108> cubeVertices = {
        -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f,
        -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f, -0.5f
    };

    inline constexpr std::array<float, 18> squareVertices = {
        -0.6f, -0.6f, 0.0f,
         0.6f, -0.6f, 0.0f,
         0.6f,  0.6f, 0.0f,
         0.6f,  0.6f, 0.0f,
        -0.6f,  0.6f, 0.0f,
        -0.6f, -0.6f, 0.0f
    };

    inline constexpr std::array<float, 144> coloredCubeVertices = {
        -0.5f, -0.5f,  0.5f, 1.0f, 0.1f, 0.1f,
         0.5f, -0.5f,  0.5f, 1.0f, 0.1f, 0.1f,
         0.5f,  0.5f,  0.5f, 1.0f, 0.1f, 0.1f,
        -0.5f,  0.5f,  0.5f, 1.0f, 0.1f, 0.1f,

        -0.5f, -0.5f, -0.5f, 0.1f, 1.0f, 0.1f,
         0.5f, -0.5f, -0.5f, 0.1f, 1.0f, 0.1f,
         0.5f,  0.5f, -0.5f, 0.1f, 1.0f, 0.1f,
        -0.5f,  0.5f, -0.5f, 0.1f, 1.0f, 0.1f,

        -0.5f,  0.5f,  0.5f, 0.1f, 0.1f, 1.0f,
         0.5f,  0.5f,  0.5f, 0.1f, 0.1f, 1.0f,
         0.5f,  0.5f, -0.5f, 0.1f, 0.1f, 1.0f,
        -0.5f,  0.5f, -0.5f, 0.1f, 0.1f, 1.0f,

        -0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 0.1f,
         0.5f, -0.5f,  0.5f, 1.0f, 1.0f, 0.1f,
         0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.1f,
        -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.1f,

        -0.5f, -0.5f, -0.5f, 1.0f, 0.1f, 1.0f,
        -0.5f, -0.5f,  0.5f, 1.0f, 0.1f, 1.0f,
        -0.5f,  0.5f,  0.5f, 1.0f, 0.1f, 1.0f,
        -0.5f,  0.5f, -0.5f, 1.0f, 0.1f, 1.0f,

         0.5f, -0.5f, -0.5f, 0.1f, 1.0f, 1.0f,
         0.5f, -0.5f,  0.5f, 0.1f, 1.0f, 1.0f,
         0.5f,  0.5f,  0.5f, 0.1f, 1.0f, 1.0f,
         0.5f,  0.5f, -0.5f, 0.1f, 1.0f, 1.0f
    };

    inline constexpr std::array<unsigned int, 36> coloredCubeIndices = {
         0,  1,  2,  2,  3,  0,
         4,  7,  6,  6,  5,  4,
         8,  9, 10, 10, 11,  8,
        12, 15, 14, 14, 13, 12,
        16, 17, 18, 18, 19, 16,
        20, 23, 22, 22, 21, 20
    };

    inline std::vector<float> createPentagonVertices(float radius = 0.7f)
    {
        std::vector<float> pentagonVertices;
        pentagonVertices.reserve(21);
        pentagonVertices.push_back(0.0f);
        pentagonVertices.push_back(0.0f);
        pentagonVertices.push_back(0.0f);

        constexpr float pi = 3.14159265f;
        for (int i = 0; i <= 5; ++i)
        {
            const float angle = 2.0f * pi * static_cast<float>(i % 5) / 5.0f;
            pentagonVertices.push_back(cosf(angle) * radius);
            pentagonVertices.push_back(sinf(angle) * radius);
            pentagonVertices.push_back(0.0f);
        }
        return pentagonVertices;
    }
}

#endif
