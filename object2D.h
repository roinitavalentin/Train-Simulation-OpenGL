#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"


namespace object2D
{

    // Create square with given bottom left corner, length and color
    Mesh* CreateSquare(const std::string& name, glm::vec3 leftBottomCorner, float length, glm::vec3 color, bool fill = false);
    Mesh* CreateTriangle(const std::string& name, glm::vec3 corner, float sideLength, glm::vec3 color, bool fill);
    Mesh* CreateRectangle(
        const std::string& name,
        glm::vec3 leftBottomCorner,
        float width,
        float height,
        glm::vec3 color,
        bool fill
    );

    Mesh* CreateCircle(
        const std::string& name,
        glm::vec3 center,
        float radius,
        glm::vec3 color,
        bool fill
    );
    Mesh* CreateCylinder(const std::string& name, float radius, float height, glm::vec3 color);
    Mesh* CreateLocomotive(const std::string& name, glm::vec3 color);
    Mesh* CreateWagon(const std::string& name, glm::vec3 color);
	Mesh* CreateTunnelRail(const std::string& name, float length);
	Mesh* CreateNormalRail(const std::string& name, float length);
	Mesh* CreateBridgeRail(const std::string& name, float length);

    Mesh* CreateTerrainTile(const std::string& name);
    Mesh* CreateMountain(const std::string& name);
    Mesh* CreateWaterTile(const std::string& name);
    Mesh* CreateCoupling(const std::string& name);

	Mesh* CreateStation1(const std::string& name);
	Mesh* CreateStation2(const std::string& name);
    Mesh* CreateStation3(const std::string& name);

}
