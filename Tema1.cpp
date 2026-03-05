#include "lab_m1/Tema1/Tema1.h"
#include "lab_m1/Tema1/transform2D.h"
#include "lab_m1/Tema1/object2D.h"
#include <lab_m1/lab4/transform3D.h>
#include <queue>

#include <vector>
#include <iostream>
#include "core/engine.h"

using namespace std;
using namespace m1;

Tema1::Tema1()
{
}

Tema1::~Tema1()
{
}

void Tema1::Init()
{
    polygonMode = GL_FILL;

    // Init valori pentru harta
    tileSize = 10.0f;
    mapWidth = 10;
    mapHeight = 10;

    mapTiles = {
        {0,0,0,0,2,2,2,0,0,0},
        {0,0,1,1,1,0,0,0,0,0},
        {0,0,1,0,1,0,0,0,0,0},
        {0,0,1,0,1,0,0,2,2,2},
        {0,0,1,0,1,0,0,2,2,2},
        {0,0,1,1,1,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0},
        {2,2,0,0,0,1,1,1,0,0},
        {2,2,0,0,0,1,0,1,0,0},
        {0,0,0,0,0,1,1,1,0,0},
    };

    CreateMeshes();

    CreateRailroad();

    // Initializare tren
    train.currentRail = rails[0];
    train.position = rails[0]->start;
    train.angleY = rails[0]->angleY;
    train.progress = 0.0f;
    train.speed = 10.0f;
}


void Tema1::CreateMeshes()
{
    Mesh* cube = new Mesh("cube");
    cube->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "box.obj");
    meshes[cube->GetMeshID()] = cube;

    Mesh* cyl = new Mesh("cyl");
    cyl->LoadMesh(PATH_JOIN(window->props.selfDir, RESOURCE_PATH::MODELS, "primitives"), "sphere.obj");
    meshes[cyl->GetMeshID()] = cyl;

    Mesh* wheel = object2D::CreateCylinder("wheel", 0.45f, 0.4f, glm::vec3(1, 0, 0));
    meshes["wheel"] = wheel;

    Mesh* locomotive = object2D::CreateLocomotive("locomotive", glm::vec3(0.2f, 0.7f, 0.2f));
    meshes["locomotive"] = locomotive;

    Mesh* wagon = object2D::CreateWagon("wagon", glm::vec3(0.2f, 0.7f, 0.2f));
    meshes["wagon"] = wagon;

    Mesh* normalRail = object2D::CreateNormalRail("rail_normal", 1.0f);
    meshes["rail_normal"] = normalRail;

    Mesh* bridgeRail = object2D::CreateBridgeRail("rail_bridge", 1.0f);
    meshes["rail_bridge"] = bridgeRail;

    Mesh* tunnelRail = object2D::CreateTunnelRail("rail_tunnel", 1.0f);
    meshes["rail_tunnel"] = tunnelRail;

    Mesh* tile = object2D::CreateTerrainTile("tile");
    meshes["tile"] = tile;

    Mesh* mountain = object2D::CreateMountain("mountain");
    meshes["mountain"] = mountain;

    Mesh* water = object2D::CreateWaterTile("water");
    meshes["water"] = water;

    Mesh* coupling = object2D::CreateCoupling("coupling");
    meshes["coupling"] = coupling;

    Mesh* station1 = object2D::CreateStation1("station1");
    meshes["station1"] = station1;

    Mesh* station2 = object2D::CreateStation2("station2");
    meshes["station2"] = station2;

    Mesh* station3 = object2D::CreateStation3("station3");
    meshes["station3"] = station3;

}

void Tema1::FrameStart()
{
    // Clears the color buffer (using the previously set color) and depth buffer
    glClearColor(0.5f, 0.7f, 0.9f, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Tema1::RenderScene()
{
    DrawTerrain();

    // Deseneaza sinele
    for (Rail* r : rails)
    {
        DrawRail(r);
    }

    DrawStations();
    // Deseneaza locomotiva
    DrawLocomotive();

    // Deseneaza vagoanele + cuplajele
    float wagonDistance = 2.5f;
    Rail* currentRail = train.currentRail;
    float currentProgress = train.progress;

    glm::vec3 prevPos = train.position;  // Pozitia locomotivei
    float prevAngle = train.angleY;

    for (int i = 1; i <= 3; i++)
    {
        float distanceBehind = wagonDistance * i;
        float progressBehind = currentProgress - (distanceBehind / currentRail->length);

        Rail* wagonRail = currentRail;

        while (progressBehind < 0.0f && wagonRail != nullptr)
        {
            Rail* prevRail = nullptr;
            for (Rail* r : rails)
            {
                if (r->next == wagonRail)
                {
                    prevRail = r;
                    break;
                }
            }

            if (prevRail)
            {
                wagonRail = prevRail;
                progressBehind += 1.0f;
            }
            else
            {
                progressBehind = 0.0f;
                break;
            }
        }

        glm::vec3 wagonPos = wagonRail->start * (1.0f - progressBehind) + wagonRail->end * progressBehind;
        float wagonAngle = wagonRail->angleY;

        // Deseneaza cuplajul intre vagonul anterior si vagonul curent
        DrawCoupling(prevPos, wagonPos, prevAngle);

        // Deseneaza vagonul
        DrawWagon(wagonPos, wagonAngle);

        // Actualizeaza pentru urmatorul cuplaj
        prevPos = wagonPos;
        prevAngle = wagonAngle;
    }
}

void Tema1::Update(float deltaTimeSeconds)
{
    glLineWidth(3);
    glPointSize(5);
    glPolygonMode(GL_FRONT_AND_BACK, polygonMode);

    // Sets the screen area where to draw - MAIN VIEWPORT
    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);

    RenderScene();
    DrawCoordinateSystem();

    // MINI VIEWPORT
    glClear(GL_DEPTH_BUFFER_BIT);
    glViewport(miniViewportArea.x, miniViewportArea.y, miniViewportArea.width, miniViewportArea.height);

    RenderScene();
    DrawCoordinateSystem();

    // Actualizeaza trenul
    UpdateTrain(deltaTimeSeconds);
}

void Tema1::OnInputUpdate(float deltaTime, int mods)
{
}

void Tema1::OnKeyPress(int key, int mods)
{
    float moveStep = 10.0f;
    if (key == GLFW_KEY_I) miniViewportArea.y += moveStep;
    if (key == GLFW_KEY_K) miniViewportArea.y -= moveStep;
    if (key == GLFW_KEY_J) miniViewportArea.x -= moveStep;
    if (key == GLFW_KEY_L) miniViewportArea.x += moveStep;

    float scaleStep = 10.0f;
    if (key == GLFW_KEY_U) {
        miniViewportArea.width = glm::max(10.0f, miniViewportArea.width - scaleStep);
        miniViewportArea.height = glm::max(10.0f, miniViewportArea.height - scaleStep);
    }
    if (key == GLFW_KEY_O) {
        miniViewportArea.width += scaleStep;
        miniViewportArea.height += scaleStep;
    }
}

void Tema1::CreateRailroad()
{
    rails.clear();

    // Traseu mare
    std::vector<glm::vec3> pts = {
        {-20, 0.1f, -20},  // stanga sus
        {20,  0.1f, -20},  // dreapta sus
        {30,  0.1f, 0},    // curba dreapta
        {20,  0.1f, 20},   // dreapta jos
        {-20, 0.1f, 20},   // stanga jos
        {-30, 0.1f, 0}     // curba stanga
    };

    float stepSize = 0.5f;   // micro-segmente foarte mici -> precizie mare

    for (int i = 0; i < pts.size(); i++)
    {
        glm::vec3 start = pts[i];
        glm::vec3 end = pts[(i + 1) % pts.size()];

        glm::vec3 dir = end - start;
        float fullLength = glm::length(dir);
        glm::vec3 dirNorm = glm::normalize(dir);

        float angleY = atan2(dir.x, dir.z);

        int numSteps = (int)(fullLength / stepSize);
        if (numSteps < 1) numSteps = 1;

        for (int j = 0; j < numSteps; j++)
        {
            Rail* r = new Rail();

            float t1 = (float)j / numSteps;
            float t2 = (float)(j + 1) / numSteps;

            r->start = start + dirNorm * (t1 * fullLength);
            r->end = start + dirNorm * (t2 * fullLength);

            glm::vec3 segDir = r->end - r->start;
            r->length = glm::length(segDir);
            r->angleY = angleY;
            r->next = nullptr;

            // Luam tile-ul de sub midpoint
            glm::vec3 mid = (r->start + r->end) * 0.5f;

            int tx = GetTileX(mid.x);
            int ty = GetTileY(mid.z);

            r->type = mapTiles[ty][tx];
            // 0 = normal, 1 = pod (apa), 2 = tunel (munte)

            rails.push_back(r);
        }
    }

    // Conectam sinele intr-un lant circular
    for (int i = 0; i < rails.size(); i++)
        rails[i]->next = rails[(i + 1) % rails.size()];
}


void Tema1::DrawRail(Rail* r)
{
    glm::vec3 start = r->start;
    glm::vec3 end = r->end;
    glm::vec3 mid = (start + end) * 0.5f;

    float length = r->length;
    float angleY = r->angleY;

    glm::mat4 model = glm::mat4(1);
    model *= transform3D::Translate(mid.x, mid.y, mid.z);
    model *= transform3D::RotateOY(angleY);
    // Scalam uniform pe toate axele pentru a pastra proportiile segmentelor
    model *= transform3D::Scale(1.0f, 1.0f, length);

    shaders["VertexColor"]->Use();

    // Alege mesh-ul potrivit in functie de tip
    if (r->type == 0) {
        RenderMesh(meshes["rail_normal"], shaders["VertexColor"], model);
    }
    else if (r->type == 1) {
        RenderMesh(meshes["rail_bridge"], shaders["VertexColor"], model);
    }
    else if (r->type == 2) {
        RenderMesh(meshes["rail_tunnel"], shaders["VertexColor"], model);
    }
}

void Tema1::DrawLocomotive()
{
    glm::mat4 model = glm::mat4(1);
    model *= transform3D::Translate(train.position.x, 0.0f, train.position.z);
    model *= transform3D::RotateOY(train.angleY);

    shaders["VertexColor"]->Use();
    RenderMesh(meshes["locomotive"], shaders["VertexColor"], model);
}

void Tema1::DrawWagon(glm::vec3 position, float angleY)
{
    glm::mat4 model = glm::mat4(1);
    model *= transform3D::Translate(position.x, 0.0f, position.z);
    model *= transform3D::RotateOY(angleY);

    shaders["VertexColor"]->Use();
    RenderMesh(meshes["wagon"], shaders["VertexColor"], model);
}

void Tema1::UpdateTrain(float deltaTime)
{
    Rail* r = train.currentRail;

    // Avansam progresul
    train.progress += (train.speed * deltaTime) / r->length;

    if (train.progress >= 1.0f)
    {
        train.progress = 0.0f;
        train.currentRail = r->next;   // urmatorul segment
        r = train.currentRail;
    }

    // Interpolam pozitia
    train.position = r->start * (1.0f - train.progress) + r->end * train.progress;

    // Unghiul este acelasi cu rail-ul curent
    train.angleY = r->angleY;
}

void Tema1::DrawTerrain()
{
    for (int y = 0; y < mapHeight; y++)
    {
        for (int x = 0; x < mapWidth; x++)
        {
            int type = mapTiles[y][x];

            std::string meshName;

            if (type == 0) {
                meshName = "tile";
            }
            else if (type == 1) {
                meshName = "water";
            }
            else if (type == 2) {
                meshName = "mountain";
            }

            glm::mat4 model = glm::mat4(1);

            // toate tile urile la acelasi nivel
            model *= transform3D::Translate(
                x * tileSize - mapWidth * tileSize / 2.0f,
                0.0f,  // Toate la nivel 0
                y * tileSize - mapHeight * tileSize / 2.0f
            );
            model *= transform3D::Scale(tileSize, 1, tileSize);

            RenderMesh(meshes[meshName], shaders["VertexColor"], model);
        }
    }
}

void Tema1::DrawCoupling(glm::vec3 pos1, glm::vec3 pos2, float angleY)
{
    // Calculeaza mijlocul si lungimea cuplajului
    glm::vec3 mid = (pos1 + pos2) * 0.5f;
    float distance = glm::distance(pos1, pos2);

    // Calculeaza unghiul intre cele doua pozitii
    glm::vec3 dir = pos2 - pos1;
    float angle = atan2(dir.x, dir.z);

    glm::mat4 model = glm::mat4(1);
    model *= transform3D::Translate(mid.x, 0.3f, mid.z);  // la inaltimea platformei
    model *= transform3D::RotateOY(angle);
    model *= transform3D::Scale(1.0f, 1.0f, distance);  // scaleaza la lungimea necesara

    shaders["VertexColor"]->Use();
    RenderMesh(meshes["coupling"], shaders["VertexColor"], model);
}

int Tema1::GetTileX(float worldX)
{
    // Translateaza coordonata lumii in coordonata hartii
    float offsetX = worldX + (mapWidth * tileSize) / 2.0f;
    int tileX = (int)(offsetX / tileSize);

    return glm::clamp(tileX, 0, mapWidth - 1);
}

int Tema1::GetTileY(float worldZ)
{
    float offsetZ = worldZ + (mapHeight * tileSize) / 2.0f;
    int tileY = (int)(offsetZ / tileSize);

    return glm::clamp(tileY, 0, mapHeight - 1);
}

void Tema1::DrawStations()
{
    // Gara 1
    glm::mat4 model1 = glm::mat4(1);
    model1 *= transform3D::Translate(-22, 0, -20);
    model1 *= transform3D::RotateOY(glm::radians(45.0f));
    RenderMesh(meshes["station1"], shaders["VertexColor"], model1);

    // Gara 2
    glm::mat4 model2 = glm::mat4(1);
    model2 *= transform3D::Translate(24, 0, -20);
    model2 *= transform3D::RotateOY(glm::radians(-90.0f));
    RenderMesh(meshes["station2"], shaders["VertexColor"], model2);

    // Gara 3 (in L) 
    glm::mat4 model3 = glm::mat4(1);
    model3 *= transform3D::Translate(-15, 0, 23);
    model3 *= transform3D::RotateOY(glm::radians(180.0f));
    RenderMesh(meshes["station3"], shaders["VertexColor"], model3);
}