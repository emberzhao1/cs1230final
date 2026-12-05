#pragma once

#include <vector>
#include <glm/glm.hpp>
#include "settings.h"
#include <GL/glew.h>

class Cylinder
{
public:
    std::vector<GLfloat> updateParams(int param1, int param2);
    std::vector<GLfloat> generateShape() { return m_vertexData; }

private:
    void insertVec3(std::vector<float> &data, glm::vec3 v);
    void setVertexData();
    void makeSlopeSlice(float currentTheta, float nextTheta);
    void makeSlopeTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight);
    glm::vec3 slopeNorm(glm::vec3& pt);
    void makeCapSlice(float currentTheta, float nextTheta);
    void makeCapTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight, glm::vec3 n);

    std::vector<GLfloat> m_vertexData;
    int m_param1;
    int m_param2;
    float m_radius = 0.5;
};
