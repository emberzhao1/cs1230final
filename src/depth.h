#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "settings.h"
#include "camera.h"
#include "utils/scenedata.h"
#include "utils/sceneparser.h"


void makeDepth(GLuint& depth_map, size_t i, float map_width, float map_height);

glm::mat4 calculateLightMatrix(SceneLightData light, Camera camera);
