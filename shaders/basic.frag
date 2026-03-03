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
