#include "cone.h"

void Cone::updateParams(int param1, int param2) {
    m_vertexData = std::vector<float>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
}

// Task 8: create function(s) to make tiles which you can call later on
// Note: Consider your makeTile() functions from Sphere and Cube
void Cone::makeCapTile(glm::vec3 topLeft,
                       glm::vec3 topRight,
                       glm::vec3 bottomLeft,
                       glm::vec3 bottomRight) {
    glm::vec3 normal = glm::vec3(0.0f, -1.0f, 0.0f);
    // ordering clockwise instead of counterclock wise because y faces down?
    // triangle 1
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, normal);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, normal);

    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, normal);

    // triangle 2
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, normal);

    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, normal);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, normal);
}

void Cone::makeCapSlice(float currentTheta, float nextTheta){
    // Task 8: create a slice of the cap face using your
    //         make tile function(s)
    // Note: think about how param 1 comes into play here!
    float rStep = 0.5f/ m_param1;
    float y = -0.5f;
    for (int i = 0; i < m_param1; i++){
        float currentR = i * rStep;
        float nextR = (i + 1) * rStep;
        glm::vec3 subTopLeft = glm::vec3(currentR * glm::cos(currentTheta), y, currentR * glm::sin(currentTheta));
        glm::vec3 subTopRight = glm::vec3(currentR * glm::cos(nextTheta), y, currentR * glm::sin(nextTheta));
        glm::vec3 subBottomLeft = glm::vec3(nextR * glm::cos(currentTheta), y, nextR * glm::sin(currentTheta));
        glm::vec3 subBottomRight = glm::vec3(nextR * glm::cos(nextTheta), y, nextR * glm::sin(nextTheta));

        makeCapTile(subTopLeft, subTopRight, subBottomLeft, subBottomRight);
    }
}
glm::vec3 Cone::calcNorm(glm::vec3& pt) {
    float xNorm = (2 * pt.x);
    float yNorm = -(1.f/4.f) * (2.f * pt.y - 1.f);
    float zNorm = (2 * pt.z);

    return glm::normalize(glm::vec3{ xNorm, yNorm, zNorm });
}
void Cone::makeSlopeTile(glm::vec3 topLeft,
                         glm::vec3 topRight,
                         glm::vec3 bottomLeft,
                         glm::vec3 bottomRight){
    glm::vec3 tipNormal = glm::normalize(calcNorm(bottomLeft) + calcNorm(bottomRight));
    glm::vec3 normTL = (topLeft.y >= 0.499f) ? tipNormal  : calcNorm(topLeft);
    glm::vec3 normTR = (topRight.y >= 0.499f) ? tipNormal : calcNorm(topRight);
    glm::vec3 normBL = calcNorm(bottomLeft);
    glm::vec3 normBR = calcNorm(bottomRight);

    // Triangle 1
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, normTL);

    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, normBR);

    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, normBL);

    // Triangle 2
    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, normTR);

    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, normBR);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, normTL);
}
void Cone::makeSlopeSlice(float currentTheta, float nextTheta){
    // Task 9: create a single sloped face using your make
    //         tile function(s)
    // Note: think about how param 1 comes into play here!

    float yStep = 1.0f/static_cast<float>(m_param1); // total height = 1.0
    float rStep = 0.5f/static_cast<float>(m_param1);

    for (int i = 0; i < m_param1; i++){

        float currentY = -0.5f + (i * yStep);
        float nextY = -0.5f + ((i + 1) * yStep);

        float currentR = 0.5f - (i * rStep);
        float nextR = 0.5f - ((i + 1) * rStep);

        glm::vec3 subTopLeft = glm::vec3(nextR * glm::cos(currentTheta), nextY, nextR * glm::sin(currentTheta));
        glm::vec3 subTopRight = glm::vec3(nextR * glm::cos(nextTheta), nextY, nextR * glm::sin(nextTheta));
        glm::vec3 subBottomLeft = glm::vec3(currentR * glm::cos(currentTheta), currentY, currentR * glm::sin(currentTheta));
        glm::vec3 subBottomRight = glm::vec3(currentR * glm::cos(nextTheta), currentY, currentR * glm::sin(nextTheta));

        makeSlopeTile(subTopLeft, subTopRight, subBottomLeft, subBottomRight);
    }

}

void Cone::makeWedge(float currentTheta, float nextTheta) {
    // Task 10: create a single wedge of the Cone using the
    //          makeCapSlice() and makeSlopeSlice() functions you
    //          implemented in Task 5
    makeCapSlice(currentTheta, nextTheta);
    makeSlopeSlice(currentTheta, nextTheta);
}

void Cone::setVertexData() {
    // Task 10: create a full cone using the makeWedge() function you
    //          just implemented
    m_param1 = std::max(1, m_param1);
    m_param2 = std::max(3, m_param2);
    // Note: think about how param 2 comes into play here!
    float theta = glm::radians(360.0f)/static_cast<float>(m_param2);
    for (int i = 0; i < m_param2; i++){
        float currentTheta = i * theta;
        float nextTheta = (i + 1) * theta;

        makeWedge(currentTheta, nextTheta);
    }
}

// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Cone::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
