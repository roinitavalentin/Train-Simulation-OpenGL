#pragma once

#include "components/simple_scene.h"
#include <iostream>
#include <vector>


namespace m1
{
    class Tema1 : public gfxc::SimpleScene
    {
    public:
        struct Rail {
            glm::vec3 start;
            glm::vec3 end;
            float length;
            float angleY;  // rotația în jurul axei Y
            int type;     // 0 = normal, 1 = pod, 2 = tunel
            Rail* next;
        };

        struct Train
        {
            glm::vec3 position;   // poziția trenului
            float angleY;         // orientare pe șine
            Rail* currentRail;    // segmentul curent
            float progress;       // 0 → 1 pe segment
            float speed;          // viteza trenului
        };

        struct ViewportArea
        {
            ViewportArea() : x(0), y(0), width(1), height(1) {}
            ViewportArea(int x, int y, int width, int height)
                : x(x), y(y), width(width), height(height) {
            }
            int x;
            int y;
            int width;
            int height;
        };
    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;

        // Scene rendering
        void RenderScene();

        // Mesh creation
        void CreateMeshes();

        // Legacy railroad creation (kept for compatibility)
        void CreateRailroad();

        // Drawing functions
        void DrawRail(Rail* rail);
        void DrawLocomotive();
        void DrawWagon(glm::vec3 position, float angleY);
        void DrawTerrain();
        void DrawCoupling(glm::vec3 pos1, glm::vec3 pos2, float angleY);
        int GetTileX(float worldX);
        int GetTileY(float worldZ);
		void DrawStations();
        int GetTypeAtPosition(glm::vec3 pos);

        // Train update
        void UpdateTrain(float deltaTime);
        

    private:
        glm::mat4 modelMatrix;
        float translateX, translateY, translateZ;
        float scaleX, scaleY, scaleZ;
        float angularStepOX, angularStepOY, angularStepOZ;
        GLenum polygonMode;
        ViewportArea miniViewportArea;
        // train system
        std::vector<Rail*> rails;
        Train train;

        // terrain
        std::vector<std::vector<int>> mapTiles;
        int mapWidth, mapHeight;
        float tileSize = 10.0f;


    };
}
