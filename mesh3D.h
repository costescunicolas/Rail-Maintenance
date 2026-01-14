#pragma once

#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

using namespace std;

namespace mesh3D
{
	Mesh* CreateSquare(const string& name, glm::vec3 color);
	Mesh* CreateCylinder(const string& name, glm::vec3 color);
	Mesh* CreateCube(const string& name, glm::vec3 color);
	Mesh* CreatePyramid(const string& name, glm::vec3 color);
	Mesh* CreateParallelogram(const std::string& name, glm::vec3 color);
}