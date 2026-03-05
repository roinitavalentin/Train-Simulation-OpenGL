#pragma once

#include "utils/glm_utils.h"

namespace transform2D
{
    // Translate matrix
    inline glm::mat3 Translate(float translateX, float translateY)
    {
        // Coloanele sunt stocate vertical (column-major)
        // Ultima coloană reprezintă translatarea
        return glm::mat3(
            1.0f, 0.0f, 0.0f,  // coloana 1
            0.0f, 1.0f, 0.0f,  // coloana 2
            translateX, translateY, 1.0f          // coloana 3
        );
    }

    // Scale matrix
    inline glm::mat3 Scale(float scaleX, float scaleY)
    {
        return glm::mat3(
            scaleX, 0.0f, 0.0f,   // coloana 1
            0.0f, scaleY, 0.0f,   // coloana 2
            0.0f, 0.0f, 1.0f      // coloana 3
        );
    }

    // Rotate matrix (în sens trigonometric, în jurul originii)
    inline glm::mat3 Rotate(float radians)
    {
        float c = cos(radians);
        float s = sin(radians);

        return glm::mat3(
            c, s, 0.0f,   // coloana 1
            -s, c, 0.0f,   // coloana 2
            0.0f, 0.0f, 1.0f // coloana 3
        );
    }
} // namespace transform2D
