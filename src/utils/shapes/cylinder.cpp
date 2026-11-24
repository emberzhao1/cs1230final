#include "Cylinder.h"

void Cylinder::updateParams(int param1, int param2) {
    m_vertexData = std::vector<float>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
}
void Cylinder::makeCapTile(glm::vec3 topLeft,
                           glm::vec3 topRight,
                           glm::vec3 bottomLeft,
                           glm::vec3 bottomRight,
                           glm::vec3 normal) {
    if (normal.y < 0.0f){
        // triangle 1
        insertVec3(m_vertexData, topLeft);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, bottomLeft);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, bottomRight);
        insertVec3(m_vertexData, normal);

        // triangle 2
        insertVec3(m_vertexData, topRight);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, topLeft);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, bottomRight);
        insertVec3(m_vertexData, normal);
    } else {
        // triangle 1
        insertVec3(m_vertexData, bottomRight);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, bottomLeft);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, topLeft);
        insertVec3(m_vertexData, normal);

        // triangle 2
        insertVec3(m_vertexData, bottomRight);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, topLeft);
        insertVec3(m_vertexData, normal);
        insertVec3(m_vertexData, topRight);
        insertVec3(m_vertexData, normal);
    }
}


void Cylinder::makeCapSlice(float currentTheta, float nextTheta, float y){
    float rStep = 0.5f/ m_param1;
    glm::vec3 normal = (y > 0.0f) ? glm::vec3(0.0f, 1.0f, 0.0f) : glm::vec3(0.0f, -1.0f, 0.0f);
    for (int i = 0; i < m_param1; i++){
        float currentR = i * rStep;
        float nextR = (i + 1) * rStep;
        glm::vec3 subTopLeft = glm::vec3(currentR * glm::cos(currentTheta), y, currentR * glm::sin(currentTheta));
        glm::vec3 subTopRight = glm::vec3(currentR * glm::cos(nextTheta), y, currentR * glm::sin(nextTheta));
        glm::vec3 subBottomLeft = glm::vec3(nextR * glm::cos(currentTheta), y, nextR * glm::sin(currentTheta));
        glm::vec3 subBottomRight = glm::vec3(nextR * glm::cos(nextTheta), y, nextR * glm::sin(nextTheta));

        makeCapTile(subTopLeft, subTopRight, subBottomLeft, subBottomRight, normal);
    }
}

void Cylinder::makeBodyTile(glm::vec3 topLeft,glm::vec3 topRight, glm::vec3 bottomLeft, glm::vec3 bottomRight){
    glm::vec3 normTL = glm::normalize(glm::vec3(topLeft.x, 0.0f, topLeft.z));
    glm::vec3 normTR = glm::normalize(glm::vec3(topRight.x, 0.0f, topRight.z));
    glm::vec3 normBL = glm::normalize(glm::vec3(bottomLeft.x, 0.0f, bottomLeft.z));
    glm::vec3 normBR = glm::normalize(glm::vec3(bottomRight.x, 0.0f, bottomRight.z));

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, normTL);

    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, normBR);

    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, normBL);

    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, normTR);

    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, normBR);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, normTL);
}


void Cylinder::makeBodySlice(float currentTheta, float nextTheta){
    float yStep = 1.0f/static_cast<float>(m_param1); // total height = 1.0
    float R = 0.5f;
    for (int i = 0; i < m_param1; i++){

        float currentY = -0.5f + (i * yStep);
        float nextY = -0.5f + ((i + 1) * yStep);

        glm::vec3 subTopLeft = glm::vec3(R * glm::cos(currentTheta), nextY, R * glm::sin(currentTheta));
        glm::vec3 subTopRight = glm::vec3(R * glm::cos(nextTheta), nextY, R * glm::sin(nextTheta));
        glm::vec3 subBottomLeft = glm::vec3(R * glm::cos(currentTheta), currentY, R * glm::sin(currentTheta));
        glm::vec3 subBottomRight = glm::vec3(R * glm::cos(nextTheta), currentY, R * glm::sin(nextTheta));

        makeBodyTile(subTopLeft, subTopRight, subBottomLeft, subBottomRight);
    }
}


void Cylinder::setVertexData() {
    m_param1 = std::max(1, m_param1);
    m_param2 = std::max(3, m_param2);
    // TODO for Project 5: Lights, Camera
    float theta = glm::radians(360.0f)/static_cast<float>(m_param2);
    for (int i = 0; i < m_param2; i++){
        float currentTheta = i * theta;
        float nextTheta = (i + 1) * theta;

        makeWedge(currentTheta, nextTheta);
    }
}


void Cylinder::makeWedge(float currentTheta, float nextTheta) {
    // Task 10: create a single wedge of the Cone using the
    //          makeCapSlice() and makeSlopeSlice() functions you
    //          implemented in Task 5
    makeCapSlice(currentTheta, nextTheta, 0.5f);
    makeCapSlice(currentTheta, nextTheta, -0.5f);

    makeBodySlice(currentTheta, nextTheta);
}


// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Cylinder::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
