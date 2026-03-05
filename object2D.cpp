#include "object2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D::CreateTriangle(
    const std::string& name,
    glm::vec3 corner,
    float sideLength,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    float h = sideLength * sqrt(3) / 2;

    vertices.push_back(VertexFormat(corner, color));
    vertices.push_back(VertexFormat(corner + glm::vec3(sideLength, 0, 0), color));
    vertices.push_back(VertexFormat(corner + glm::vec3(sideLength / 2, h, 0), color));

    Mesh* triangle = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2 };

    if (!fill)
        triangle->SetDrawMode(GL_LINE_LOOP);
    else
        triangle->SetDrawMode(GL_TRIANGLES);

    triangle->InitFromData(vertices, indices);
    return triangle;
}

Mesh* object2D::CreateRectangle(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    float width,
    float height,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(width, 0, 0), color),
        VertexFormat(corner + glm::vec3(width, height, 0), color),
        VertexFormat(corner + glm::vec3(0, height, 0), color)
    };

    Mesh* rectangle = new Mesh(name);

    std::vector<unsigned int> indices;

    if (!fill)
    {
        indices = { 0, 1, 2, 3 };
        rectangle->SetDrawMode(GL_LINE_LOOP);
    }
    else
    {
        indices = { 0, 1, 2,  0, 2, 3 };
    }

    rectangle->InitFromData(vertices, indices);
    return rectangle;
}

Mesh* object2D::CreateCircle(
    const std::string& name,
    glm::vec3 center,
    float radius,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    int numSegments = 40;  // smooth circle

    vertices.push_back(VertexFormat(center, color)); // centrul (pentru desenare plina)

    for (int i = 0; i <= numSegments; i++)
    {
        float angle = i * 2 * M_PI / numSegments;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);

        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
        indices.push_back(i + 1);
    }

    Mesh* circle = new Mesh(name);

    if (fill)
    {
        // triangulam toate segmentele catre centrul cercului
        std::vector<unsigned int> filledIndices;
        for (int i = 1; i <= numSegments; i++)
        {
            filledIndices.push_back(0);
            filledIndices.push_back(i);
            filledIndices.push_back(i + 1);
        }
        circle->InitFromData(vertices, filledIndices);
    }
    else
    {
        circle->SetDrawMode(GL_LINE_LOOP);
        circle->InitFromData(vertices, indices);
    }

    return circle;
}

Mesh* object2D::CreateCylinder(const std::string& name, float radius, float height, glm::vec3 color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    int segments = 32; // smoothness

    // TOP CIRCLE
    int topCenterIndex = 0;
    vertices.push_back(VertexFormat(glm::vec3(0, height / 2, 0), color));

    for (int i = 0; i < segments; i++)
    {
        float angle = (float)i / segments * glm::two_pi<float>();
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, height / 2, z), color));
    }

    // Top circle indices (triangle fan)
    for (int i = 0; i < segments; i++)
    {
        indices.push_back(topCenterIndex);
        indices.push_back(1 + i);
        indices.push_back(1 + (i + 1) % segments);
    }

    // BOTTOM CIRCLE
    int bottomCenterIndex = vertices.size();
    vertices.push_back(VertexFormat(glm::vec3(0, -height / 2, 0), color));

    int bottomStartIndex = vertices.size();
    for (int i = 0; i < segments; i++)
    {
        float angle = (float)i / segments * glm::two_pi<float>();
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, -height / 2, z), color));
    }

    // Bottom circle indices (triangle fan)
    for (int i = 0; i < segments; i++)
    {
        indices.push_back(bottomCenterIndex);
        indices.push_back(bottomStartIndex + (i + 1) % segments);
        indices.push_back(bottomStartIndex + i);
    }

    // SIDE WALLS (quads → 2 triangles each)
    for (int i = 0; i < segments; i++)
    {
        int top1 = 1 + i;
        int top2 = 1 + (i + 1) % segments;
        int bottom1 = bottomStartIndex + i;
        int bottom2 = bottomStartIndex + (i + 1) % segments;

        // First triangle
        indices.push_back(top1);
        indices.push_back(bottom1);
        indices.push_back(top2);

        // Second triangle
        indices.push_back(top2);
        indices.push_back(bottom1);
        indices.push_back(bottom2);
    }

    Mesh* cyl = new Mesh(name);
    cyl->InitFromData(vertices, indices);
    return cyl;
}


Mesh* object2D::CreateLocomotive(const std::string& name, glm::vec3 color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // Adauga un cub la mesh
    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        // 8 varfuri ale cubului
        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z), // 0
            center + glm::vec3(x, -y, -z), // 1
            center + glm::vec3(x,  y, -z), // 2
            center + glm::vec3(-x,  y, -z), // 3
            center + glm::vec3(-x, -y,  z), // 4
            center + glm::vec3(x, -y,  z), // 5
            center + glm::vec3(x,  y,  z), // 6
            center + glm::vec3(-x,  y,  z)  // 7
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        // 12 triunghiuri (6 fete × 2 triunghiuri)
        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3, // fata
            4,6,5, 4,7,6, // spate
            4,5,1, 4,1,0, // jos
            3,2,6, 3,6,7, // sus
            4,0,3, 4,3,7, // stanga
            1,5,6, 1,6,2  // dreapta
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    // Adauga un cilindru la mesh
    auto addCylinder = [&](glm::vec3 center, float radius, float height,
        glm::vec3 col, int segments = 16, bool rotateX = false) {
            unsigned int baseIdx = vertices.size();

            // TOP CIRCLE
            glm::vec3 topCenter = rotateX ? glm::vec3(height / 2, 0, 0) : glm::vec3(0, height / 2, 0);
            vertices.push_back(VertexFormat(center + topCenter, col));
            int topCenterIdx = 0;

            for (int i = 0; i < segments; i++) {
                float angle = (float)i / segments * glm::two_pi<float>();
                float c = radius * cos(angle);
                float s = radius * sin(angle);
                glm::vec3 pos = rotateX ? glm::vec3(height / 2, c, s) : glm::vec3(c, height / 2, s);
                vertices.push_back(VertexFormat(center + pos, col));
            }

            for (int i = 0; i < segments; i++) {
                indices.push_back(baseIdx + topCenterIdx);
                indices.push_back(baseIdx + 1 + i);
                indices.push_back(baseIdx + 1 + (i + 1) % segments);
            }

            // BOTTOM CIRCLE
            int bottomCenterIdx = vertices.size() - baseIdx;
            glm::vec3 bottomCenter = rotateX ? glm::vec3(-height / 2, 0, 0) : glm::vec3(0, -height / 2, 0);
            vertices.push_back(VertexFormat(center + bottomCenter, col));

            int bottomStartIdx = vertices.size() - baseIdx;
            for (int i = 0; i < segments; i++) {
                float angle = (float)i / segments * glm::two_pi<float>();
                float c = radius * cos(angle);
                float s = radius * sin(angle);
                glm::vec3 pos = rotateX ? glm::vec3(-height / 2, c, s) : glm::vec3(c, -height / 2, s);
                vertices.push_back(VertexFormat(center + pos, col));
            }

            for (int i = 0; i < segments; i++) {
                indices.push_back(baseIdx + bottomCenterIdx);
                indices.push_back(baseIdx + bottomStartIdx + (i + 1) % segments);
                indices.push_back(baseIdx + bottomStartIdx + i);
            }

            // SIDE WALLS
            for (int i = 0; i < segments; i++) {
                int top1 = baseIdx + 1 + i;
                int top2 = baseIdx + 1 + (i + 1) % segments;
                int bottom1 = baseIdx + bottomStartIdx + i;
                int bottom2 = baseIdx + bottomStartIdx + (i + 1) % segments;

                indices.push_back(top1);
                indices.push_back(bottom1);
                indices.push_back(top2);

                indices.push_back(top2);
                indices.push_back(bottom1);
                indices.push_back(bottom2);
            }
        };

    // Helper pentru cilindru orizontal pe axa Z (in directia de mers)
    auto addCylinderZ = [&](glm::vec3 center, float radius, float length,
        glm::vec3 col, int segments = 16) {
            unsigned int baseIdx = vertices.size();

            // Cilindru intins pe axa Z
            glm::vec3 frontCenter = glm::vec3(0, 0, length / 2);
            vertices.push_back(VertexFormat(center + frontCenter, col));

            for (int i = 0; i < segments; i++) {
                float angle = (float)i / segments * glm::two_pi<float>();
                float x = radius * cos(angle);
                float y = radius * sin(angle);
                vertices.push_back(VertexFormat(center + glm::vec3(x, y, length / 2), col));
            }

            for (int i = 0; i < segments; i++) {
                indices.push_back(baseIdx);
                indices.push_back(baseIdx + 1 + i);
                indices.push_back(baseIdx + 1 + (i + 1) % segments);
            }

            int backCenterIdx = vertices.size() - baseIdx;
            glm::vec3 backCenter = glm::vec3(0, 0, -length / 2);
            vertices.push_back(VertexFormat(center + backCenter, col));

            int backStartIdx = vertices.size() - baseIdx;
            for (int i = 0; i < segments; i++) {
                float angle = (float)i / segments * glm::two_pi<float>();
                float x = radius * cos(angle);
                float y = radius * sin(angle);
                vertices.push_back(VertexFormat(center + glm::vec3(x, y, -length / 2), col));
            }

            for (int i = 0; i < segments; i++) {
                indices.push_back(baseIdx + backCenterIdx);
                indices.push_back(baseIdx + backStartIdx + (i + 1) % segments);
                indices.push_back(baseIdx + backStartIdx + i);
            }

            for (int i = 0; i < segments; i++) {
                int front1 = baseIdx + 1 + i;
                int front2 = baseIdx + 1 + (i + 1) % segments;
                int back1 = baseIdx + backStartIdx + i;
                int back2 = baseIdx + backStartIdx + (i + 1) % segments;

                indices.push_back(front1);
                indices.push_back(back1);
                indices.push_back(front2);

                indices.push_back(front2);
                indices.push_back(back1);
                indices.push_back(back2);
            }
        };

    // Locomotiva propriu zisa

    // 1. Rotile
    glm::vec3 wheelColor(0.8f, 0.1f, 0.1f); // rosu
    float wheelRadius = 0.15f;
    float wheelHeight = 0.08f;
    float wheelSpacing = 0.35f;

    for (int i = 0; i < 8; i++) {
        float zPos = -1.2f + i * wheelSpacing;
        // Roata stanga - cu rotatie pe OX
        addCylinder(glm::vec3(-0.4f, 0.15f, zPos), wheelRadius, wheelHeight, wheelColor, 16, true);
        // Roata dreapta - cu rotatie pe OX
        addCylinder(glm::vec3(0.4f, 0.15f, zPos), wheelRadius, wheelHeight, wheelColor, 16, true);
    }

    // Platforma
    glm::vec3 platformColor(0.8f, 0.7f, 0.2f); // galben
    addCube(glm::vec3(0, 0.3f, 0), glm::vec3(1.0f, 0.05f, 2.8f), platformColor);

    // Corp inferior
    glm::vec3 bodyColor(0.2f, 0.7f, 0.2f); // verde
    addCube(glm::vec3(0, 0.65f, -0.3f), glm::vec3(0.8f, 0.5f, 2.0f), bodyColor);

    // Cilindru albastru
    glm::vec3 cabinColor(0.2f, 0.3f, 0.9f); // albastru
    float cylinderLength = 0.8f;
    float cylinderRadius = 0.25f;
    // Partea din spate a cilindrului trebuie sa fie la z = 0.7f (unde se termina paralelipipedul)
    addCylinderZ(glm::vec3(0, 0.6f, 1.1f), cylinderRadius, cylinderLength, cabinColor, 20);

    // 5. Chestia neagra
    glm::vec3 chimneyColor(0.15f, 0.15f, 0.15f); // negru
    float chimneyLength = 0.25f;
    // Pozitionat la capatul frontal al cilindrului albastru
    addCylinderZ(glm::vec3(0, 0.6f, 1.5f + chimneyLength / 2), 0.08f, chimneyLength, chimneyColor, 12);

    Mesh* locomotive = new Mesh(name);
    locomotive->InitFromData(vertices, indices);
    return locomotive;
}

Mesh* object2D::CreateWagon(const std::string& name, glm::vec3 color)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // Adauga un cub la mesh
    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        // 8 varfuri ale cubului
        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z), // 0
            center + glm::vec3(x, -y, -z), // 1
            center + glm::vec3(x,  y, -z), // 2
            center + glm::vec3(-x,  y, -z), // 3
            center + glm::vec3(-x, -y,  z), // 4
            center + glm::vec3(x, -y,  z), // 5
            center + glm::vec3(x,  y,  z), // 6
            center + glm::vec3(-x,  y,  z)  // 7
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        // 12 triunghiuri (6 fete × 2 triunghiuri)
        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3, // fata
            4,6,5, 4,7,6, // spate
            4,5,1, 4,1,0, // jos
            3,2,6, 3,6,7, // sus
            4,0,3, 4,3,7, // stanga
            1,5,6, 1,6,2  // dreapta
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    // Adauga un cilindru la mesh
    auto addCylinder = [&](glm::vec3 center, float radius, float height,
        glm::vec3 col, int segments = 16, bool rotateX = false) {
            unsigned int baseIdx = vertices.size();

            // TOP CIRCLE
            glm::vec3 topCenter = rotateX ? glm::vec3(height / 2, 0, 0) : glm::vec3(0, height / 2, 0);
            vertices.push_back(VertexFormat(center + topCenter, col));
            int topCenterIdx = 0;

            for (int i = 0; i < segments; i++) {
                float angle = (float)i / segments * glm::two_pi<float>();
                float c = radius * cos(angle);
                float s = radius * sin(angle);
                glm::vec3 pos = rotateX ? glm::vec3(height / 2, c, s) : glm::vec3(c, height / 2, s);
                vertices.push_back(VertexFormat(center + pos, col));
            }

            for (int i = 0; i < segments; i++) {
                indices.push_back(baseIdx + topCenterIdx);
                indices.push_back(baseIdx + 1 + i);
                indices.push_back(baseIdx + 1 + (i + 1) % segments);
            }

            // BOTTOM CIRCLE
            int bottomCenterIdx = vertices.size() - baseIdx;
            glm::vec3 bottomCenter = rotateX ? glm::vec3(-height / 2, 0, 0) : glm::vec3(0, -height / 2, 0);
            vertices.push_back(VertexFormat(center + bottomCenter, col));

            int bottomStartIdx = vertices.size() - baseIdx;
            for (int i = 0; i < segments; i++) {
                float angle = (float)i / segments * glm::two_pi<float>();
                float c = radius * cos(angle);
                float s = radius * sin(angle);
                glm::vec3 pos = rotateX ? glm::vec3(-height / 2, c, s) : glm::vec3(c, -height / 2, s);
                vertices.push_back(VertexFormat(center + pos, col));
            }

            for (int i = 0; i < segments; i++) {
                indices.push_back(baseIdx + bottomCenterIdx);
                indices.push_back(baseIdx + bottomStartIdx + (i + 1) % segments);
                indices.push_back(baseIdx + bottomStartIdx + i);
            }

            // SIDE WALLS
            for (int i = 0; i < segments; i++) {
                int top1 = baseIdx + 1 + i;
                int top2 = baseIdx + 1 + (i + 1) % segments;
                int bottom1 = baseIdx + bottomStartIdx + i;
                int bottom2 = baseIdx + bottomStartIdx + (i + 1) % segments;

                indices.push_back(top1);
                indices.push_back(bottom1);
                indices.push_back(top2);

                indices.push_back(top2);
                indices.push_back(bottom1);
                indices.push_back(bottom2);
            }
        };

	// Vagonul propriu zis

    // Rotile (de la vagon)
    glm::vec3 wheelColor(0.8f, 0.1f, 0.1f); // rosu
    float wheelRadius = 0.15f;
    float wheelHeight = 0.08f;

    // Perechea din fata (z = 0.6)
    addCylinder(glm::vec3(-0.4f, 0.15f, 0.6f), wheelRadius, wheelHeight, wheelColor, 16, true);
    addCylinder(glm::vec3(0.4f, 0.15f, 0.6f), wheelRadius, wheelHeight, wheelColor, 16, true);

    // Perechea din spate (z = -0.6)
    addCylinder(glm::vec3(-0.4f, 0.15f, -0.6f), wheelRadius, wheelHeight, wheelColor, 16, true);
    addCylinder(glm::vec3(0.4f, 0.15f, -0.6f), wheelRadius, wheelHeight, wheelColor, 16, true);

    // Platforma
    glm::vec3 platformColor(0.8f, 0.7f, 0.2f); // galben
    addCube(glm::vec3(0, 0.3f, 0), glm::vec3(1.0f, 0.05f, 1.6f), platformColor);

    // Corpul
    glm::vec3 bodyColor(0.2f, 0.7f, 0.2f); // verde
    addCube(glm::vec3(0, 0.65f, 0), glm::vec3(0.9f, 0.6f, 1.4f), bodyColor);

    Mesh* wagon = new Mesh(name);
    wagon->InitFromData(vertices, indices);
    return wagon;
}


// sina normala - paralelipiped simplu negru
Mesh* object2D::CreateNormalRail(const std::string& name, float length)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 color(0.1f, 0.1f, 0.1f); // negru

    float w = 0.2f;  // jumatate din latime
    float h = 0.05f; // jumatate din inaltime
    float l = length / 2.0f; // jumatate din lungime

    // 8 varfuri ale paralelipipedului (centrat in origine)
    glm::vec3 verts[8] = {
        glm::vec3(-w, -h, -l), // 0
        glm::vec3(w, -h, -l), // 1
        glm::vec3(w,  h, -l), // 2
        glm::vec3(-w,  h, -l), // 3
        glm::vec3(-w, -h,  l), // 4
        glm::vec3(w, -h,  l), // 5
        glm::vec3(w,  h,  l), // 6
        glm::vec3(-w,  h,  l)  // 7
    };

    for (int i = 0; i < 8; i++) {
        vertices.push_back(VertexFormat(verts[i], color));
    }

    // 12 triunghiuri (6 fete × 2 triunghiuri)
    unsigned int cubeIndices[] = {
        0,1,2, 0,2,3, // fata
        4,6,5, 4,7,6, // spate
        4,5,1, 4,1,0, // jos
        3,2,6, 3,6,7, // sus
        4,0,3, 4,3,7, // stanga
        1,5,6, 1,6,2  // dreapta
    };

    for (int i = 0; i < 36; i++) {
        indices.push_back(cubeIndices[i]);
    }

    Mesh* rail = new Mesh(name);
    rail->InitFromData(vertices, indices);
    return rail;
}

// Pod - 4 paralelipipede alipite pe lungime
Mesh* object2D::CreateBridgeRail(const std::string& name, float length)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 blackColor(0.1f, 0.1f, 0.1f);  // negru pentru baza
    glm::vec3 whiteColor(1.0f, 1.0f, 1.0f);  // alb pentru linii

    // Helper function pentru a adauga un cub
    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z),
            center + glm::vec3(x, -y, -z),
            center + glm::vec3(x,  y, -z),
            center + glm::vec3(-x,  y, -z),
            center + glm::vec3(-x, -y,  z),
            center + glm::vec3(x, -y,  z),
            center + glm::vec3(x,  y,  z),
            center + glm::vec3(-x,  y,  z)
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3,
            4,6,5, 4,7,6,
            4,5,1, 4,1,0,
            3,2,6, 3,6,7,
            4,0,3, 4,3,7,
            1,5,6, 1,6,2
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    float w = 0.2f;
    float h = 0.05f;
    float l = length / 2.0f;

    // Baza neagra (sina principala)
    addCube(glm::vec3(0, 0, 0), glm::vec3(w * 2, h * 2, l * 2), blackColor);

    // Cele 2 linii albe longitudinale pe partile laterale
    float lineWidth = 0.03f;
    float lineHeight = 0.01f;
    float lineOffset = w * 0.6f;  // distanta de la centru

    // Linie alba stanga
    addCube(glm::vec3(-lineOffset, h + lineHeight, 0),
        glm::vec3(lineWidth, lineHeight * 2, l * 2),
        whiteColor);

    // Linie alba dreapta
    addCube(glm::vec3(lineOffset, h + lineHeight, 0),
        glm::vec3(lineWidth, lineHeight * 2, l * 2),
        whiteColor);

    Mesh* bridge = new Mesh(name);
    bridge->InitFromData(vertices, indices);
    return bridge;
}

// Tunel - sina neagra cu patrate albe (linie discontinua)
Mesh* object2D::CreateTunnelRail(const std::string& name, float length)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 blackColor(0.1f, 0.1f, 0.1f);  // negru pentru baza
    glm::vec3 whiteColor(1.0f, 1.0f, 1.0f);  // alb pentru patrate

    // Helper function pentru a adauga un cub
    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z),
            center + glm::vec3(x, -y, -z),
            center + glm::vec3(x,  y, -z),
            center + glm::vec3(-x,  y, -z),
            center + glm::vec3(-x, -y,  z),
            center + glm::vec3(x, -y,  z),
            center + glm::vec3(x,  y,  z),
            center + glm::vec3(-x,  y,  z)
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3,
            4,6,5, 4,7,6,
            4,5,1, 4,1,0,
            3,2,6, 3,6,7,
            4,0,3, 4,3,7,
            1,5,6, 1,6,2
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    float w = 0.2f;
    float h = 0.05f;
    float l = length / 2.0f;

    // Baza neagra (sina principala)
    addCube(glm::vec3(0, 0, 0), glm::vec3(w * 2, h * 2, l * 2), blackColor);

    // Patrate albe pe mijloc (linie discontinua)
    int numSquares = 4;  // numar de patrate
    float squareSize = 0.12f;  // dimensiunea unui patrat
    float squareHeight = 0.01f;
    float spacing = (length * 0.8f) / (numSquares - 1);  // spatierea intre patrate

    float startZ = -length * 0.4f;  // incepe de la 40% din lungime

    for (int i = 0; i < numSquares; i++) {
        float zPos = startZ + i * spacing;
        addCube(glm::vec3(0, h + squareHeight, zPos),
            glm::vec3(squareSize, squareHeight * 2, squareSize),
            whiteColor);
    }

    Mesh* tunnel = new Mesh(name);
    tunnel->InitFromData(vertices, indices);
    return tunnel;
}


// tile pentru teren - un patrat simplu
Mesh* object2D::CreateTerrainTile(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 color(0.5f, 0.9f, 0.5f);

    // Un patrat de 1x1 centrat in origine, pe planul XZ
    // y = 0 (nivelul solului)

    vertices = {
        VertexFormat(glm::vec3(-0.5f, 0.0f, -0.5f), color), // 0 - colt stanga-spate
        VertexFormat(glm::vec3(0.5f, 0.0f, -0.5f), color), // 1 - colt dreapta-spate
        VertexFormat(glm::vec3(0.5f, 0.0f,  0.5f), color), // 2 - colt dreapta-fata
        VertexFormat(glm::vec3(-0.5f, 0.0f,  0.5f), color)  // 3 - colt stanga-fata
    };

    // Doua triunghiuri pentru a forma patratul
    indices = {
        0, 1, 2,  // primul triunghi
        0, 2, 3   // al doilea triunghi
    };

    Mesh* tile = new Mesh(name);
    tile->InitFromData(vertices, indices);
    return tile;
}

// MUNTE - un patrat plat ca celelalte (fara relief)
Mesh* object2D::CreateMountain(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 color(0.6f, 0.4f, 0.2f);

    // Un patrat de 1x1 centrat in origine, la y=0 (acelasi nivel cu celelalte)
    float y = 0.0f;

    vertices = {
        VertexFormat(glm::vec3(-0.5f, y, -0.5f), color), // 0
        VertexFormat(glm::vec3(0.5f, y, -0.5f), color), // 1
        VertexFormat(glm::vec3(0.5f, y,  0.5f), color), // 2
        VertexFormat(glm::vec3(-0.5f, y,  0.5f), color)  // 3
    };

    indices = {
        0, 1, 2,
        0, 2, 3
    };

    Mesh* mountain = new Mesh(name);
    mountain->InitFromData(vertices, indices);
    return mountain;
}

// apa
Mesh* object2D::CreateWaterTile(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 color(0.2f, 0.5f, 0.9f);

    // Un patrat de 1x1 centrat in origine, la y=0.02 (putin deasupra solului)
    float y = 0.02f;

    vertices = {
        VertexFormat(glm::vec3(-0.5f, y, -0.5f), color), // 0
        VertexFormat(glm::vec3(0.5f, y, -0.5f), color), // 1
        VertexFormat(glm::vec3(0.5f, y,  0.5f), color), // 2
        VertexFormat(glm::vec3(-0.5f, y,  0.5f), color)  // 3
    };

    indices = {
        0, 1, 2,
        0, 2, 3
    };

    Mesh* water = new Mesh(name);
    water->InitFromData(vertices, indices);
    return water;
}

Mesh* object2D::CreateCoupling(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    // Culoare gri inchis pentru cuplaj
    glm::vec3 color(0.3f, 0.3f, 0.3f);

    float radius = 0.05f;  // foarte subtire
    float length = 1.0f;   // lungimea va fi scalata dinamic
    int segments = 8;      // nu trebuie multe segmente

    unsigned int baseIdx = 0;

    // Cilindru orizontal pe axa Z (rotit pe X)
    // TOP CIRCLE (capatul din fata)
    vertices.push_back(VertexFormat(glm::vec3(0, 0, length / 2), color));

    for (int i = 0; i < segments; i++) {
        float angle = (float)i / segments * glm::two_pi<float>();
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, length / 2), color));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(baseIdx);
        indices.push_back(baseIdx + 1 + i);
        indices.push_back(baseIdx + 1 + (i + 1) % segments);
    }

    // BOTTOM CIRCLE (capatul din spate)
    int bottomCenterIdx = vertices.size();
    vertices.push_back(VertexFormat(glm::vec3(0, 0, -length / 2), color));

    int bottomStartIdx = vertices.size();
    for (int i = 0; i < segments; i++) {
        float angle = (float)i / segments * glm::two_pi<float>();
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, -length / 2), color));
    }

    for (int i = 0; i < segments; i++) {
        indices.push_back(bottomCenterIdx);
        indices.push_back(bottomStartIdx + (i + 1) % segments);
        indices.push_back(bottomStartIdx + i);
    }

    // SIDE WALLS
    for (int i = 0; i < segments; i++) {
        int top1 = baseIdx + 1 + i;
        int top2 = baseIdx + 1 + (i + 1) % segments;
        int bottom1 = bottomStartIdx + i;
        int bottom2 = bottomStartIdx + (i + 1) % segments;

        indices.push_back(top1);
        indices.push_back(bottom1);
        indices.push_back(top2);

        indices.push_back(top2);
        indices.push_back(bottom1);
        indices.push_back(bottom2);
    }

    Mesh* coupling = new Mesh(name);
    coupling->InitFromData(vertices, indices);
    return coupling;
}

Mesh* object2D::CreateStation1(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 yellowColor(0.9f, 0.8f, 0.3f);
    glm::vec3 redColor(0.8f, 0.2f, 0.1f);
    glm::vec3 brownColor(0.4f, 0.3f, 0.2f);

    // Helper function pentru a adauga un cub
    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z),
            center + glm::vec3(x, -y, -z),
            center + glm::vec3(x,  y, -z),
            center + glm::vec3(-x,  y, -z),
            center + glm::vec3(-x, -y,  z),
            center + glm::vec3(x, -y,  z),
            center + glm::vec3(x,  y,  z),
            center + glm::vec3(-x,  y,  z)
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3,
            4,6,5, 4,7,6,
            4,5,1, 4,1,0,
            3,2,6, 3,6,7,
            4,0,3, 4,3,7,
            1,5,6, 1,6,2
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    //  Baza/structura galbena (cladirea principala)
    addCube(glm::vec3(0, 0.4f, 0), glm::vec3(2.0f, 0.8f, 1.5f), yellowColor);

    //  Acoperis rosu (piramida simplificata - paralelipiped inalt)
    addCube(glm::vec3(0, 1.0f, 0), glm::vec3(2.2f, 0.3f, 1.7f), redColor);

    //  Usa maro in fata
    addCube(glm::vec3(0, 0.3f, 0.76f), glm::vec3(0.4f, 0.5f, 0.05f), brownColor);

    //  Ferestre (2 ferestre albastre)
    glm::vec3 windowColor(0.3f, 0.5f, 0.8f);
    addCube(glm::vec3(-0.5f, 0.5f, 0.76f), glm::vec3(0.3f, 0.2f, 0.05f), windowColor);
    addCube(glm::vec3(0.5f, 0.5f, 0.76f), glm::vec3(0.3f, 0.2f, 0.05f), windowColor);

    Mesh* station = new Mesh(name);
    station->InitFromData(vertices, indices);
    return station;
}

// Statie tip 2
Mesh* object2D::CreateStation2(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 yellowColor(0.9f, 0.8f, 0.3f);
    glm::vec3 redColor(0.8f, 0.2f, 0.1f);
    glm::vec3 brownColor(0.4f, 0.3f, 0.2f);

    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z),
            center + glm::vec3(x, -y, -z),
            center + glm::vec3(x,  y, -z),
            center + glm::vec3(-x,  y, -z),
            center + glm::vec3(-x, -y,  z),
            center + glm::vec3(x, -y,  z),
            center + glm::vec3(x,  y,  z),
            center + glm::vec3(-x,  y,  z)
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3,
            4,6,5, 4,7,6,
            4,5,1, 4,1,0,
            3,2,6, 3,6,7,
            4,0,3, 4,3,7,
            1,5,6, 1,6,2
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    // Cladire principala galbena (mai lata)
    addCube(glm::vec3(0, 0.4f, 0), glm::vec3(2.5f, 0.8f, 1.2f), yellowColor);

    // Acoperis rosu principal
    addCube(glm::vec3(0, 0.95f, 0), glm::vec3(2.7f, 0.25f, 1.4f), redColor);

    // Turn lateral galben (mai inalt)
    addCube(glm::vec3(1.5f, 0.8f, 0), glm::vec3(0.6f, 1.6f, 0.6f), yellowColor);

    // Acoperis turn (rosu, piramidal)
    addCube(glm::vec3(1.5f, 1.8f, 0), glm::vec3(0.7f, 0.3f, 0.7f), redColor);

    // Usa
    addCube(glm::vec3(-0.6f, 0.3f, 0.61f), glm::vec3(0.35f, 0.5f, 0.05f), brownColor);

    // Ferestre
    glm::vec3 windowColor(0.3f, 0.5f, 0.8f);
    addCube(glm::vec3(0.3f, 0.5f, 0.61f), glm::vec3(0.25f, 0.2f, 0.05f), windowColor);
    addCube(glm::vec3(0.8f, 0.5f, 0.61f), glm::vec3(0.25f, 0.2f, 0.05f), windowColor);

    Mesh* station = new Mesh(name);
    station->InitFromData(vertices, indices);
    return station;
}

// Statie tip 3
Mesh* object2D::CreateStation3(const std::string& name)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    glm::vec3 yellowColor(0.9f, 0.8f, 0.3f);
    glm::vec3 redColor(0.8f, 0.2f, 0.1f);
    glm::vec3 brownColor(0.4f, 0.3f, 0.2f);

    auto addCube = [&](glm::vec3 center, glm::vec3 scale, glm::vec3 col) {
        unsigned int baseIdx = vertices.size();

        float x = scale.x / 2.0f;
        float y = scale.y / 2.0f;
        float z = scale.z / 2.0f;

        glm::vec3 verts[8] = {
            center + glm::vec3(-x, -y, -z),
            center + glm::vec3(x, -y, -z),
            center + glm::vec3(x,  y, -z),
            center + glm::vec3(-x,  y, -z),
            center + glm::vec3(-x, -y,  z),
            center + glm::vec3(x, -y,  z),
            center + glm::vec3(x,  y,  z),
            center + glm::vec3(-x,  y,  z)
        };

        for (int i = 0; i < 8; i++) {
            vertices.push_back(VertexFormat(verts[i], col));
        }

        unsigned int cubeIndices[] = {
            0,1,2, 0,2,3,
            4,6,5, 4,7,6,
            4,5,1, 4,1,0,
            3,2,6, 3,6,7,
            4,0,3, 4,3,7,
            1,5,6, 1,6,2
        };

        for (int i = 0; i < 36; i++) {
            indices.push_back(baseIdx + cubeIndices[i]);
        }
        };

    // Corpul principal orizontal (partea lunga a lui L)
    addCube(glm::vec3(0, 0.4f, 0), glm::vec3(2.5f, 0.8f, 1.0f), yellowColor);

    // Acoperis corp principal
    addCube(glm::vec3(0, 0.95f, 0), glm::vec3(2.7f, 0.25f, 1.2f), redColor);

    // Extensie laterala (partea scurta a lui L)
    addCube(glm::vec3(-1.5f, 0.35f, -1.0f), glm::vec3(1.0f, 0.7f, 1.0f), yellowColor);

    // Acoperis extensie
    addCube(glm::vec3(-1.5f, 0.85f, -1.0f), glm::vec3(1.2f, 0.2f, 1.2f), redColor);

    // Usa in corpul principal
    addCube(glm::vec3(0.5f, 0.3f, 0.51f), glm::vec3(0.4f, 0.5f, 0.05f), brownColor);

    // Ferestre
    glm::vec3 windowColor(0.3f, 0.5f, 0.8f);
    addCube(glm::vec3(-0.5f, 0.5f, 0.51f), glm::vec3(0.3f, 0.2f, 0.05f), windowColor);
    addCube(glm::vec3(-1.0f, 0.5f, 0.51f), glm::vec3(0.3f, 0.2f, 0.05f), windowColor);
    addCube(glm::vec3(-1.5f, 0.45f, -0.51f), glm::vec3(0.25f, 0.2f, 0.05f), windowColor);

    Mesh* station = new Mesh(name);
    station->InitFromData(vertices, indices);
    return station;
}