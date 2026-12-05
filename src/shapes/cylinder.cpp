#include "cylinder.h"

std::vector<GLfloat> Cylinder::updateParams(int param1, int param2) {
    m_vertexData = std::vector<GLfloat>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
    return m_vertexData;
}

void Cylinder::makeCapTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight, glm::vec3 n) {
                        
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n);
    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, n);

}

void Cylinder::makeCapSlice(float currentTheta, float nextTheta){

    float r_step = 0.5f / m_param1;
    float cur_r = 0.5f;
    float next_r = cur_r - r_step;

    for (int i = 0; i < m_param1; ++i) {
        glm::vec3 tl(next_r * glm::cos(currentTheta), -0.5f, next_r * glm::sin(currentTheta));
        glm::vec3 tr(next_r * glm::cos(nextTheta), -0.5f, next_r * glm::sin(nextTheta));
        glm::vec3 bl(cur_r * glm::cos(currentTheta), -0.5f, cur_r * glm::sin(currentTheta));
        glm::vec3 br(cur_r * glm::cos(nextTheta), -0.5f, cur_r * glm::sin(nextTheta));
        
        makeCapTile(tl, tr, bl, br, glm::vec3(0.0f, -1.0f, 0.0f));

        glm::vec3 tl2(next_r * glm::cos(currentTheta), 0.5f, next_r * glm::sin(currentTheta));
        glm::vec3 tr2(next_r * glm::cos(nextTheta), 0.5f, next_r * glm::sin(nextTheta));
        glm::vec3 bl2(cur_r * glm::cos(currentTheta), 0.5f, cur_r * glm::sin(currentTheta));
        glm::vec3 br2(cur_r * glm::cos(nextTheta), 0.5f, cur_r * glm::sin(nextTheta));

        makeCapTile(bl2, br2, tl2, tr2, glm::vec3(0.0f, 1.0f, 0.0f));

        cur_r = next_r;
        next_r -= r_step;
    }

}

glm::vec3 Cylinder::slopeNorm(glm::vec3& pt) {
    float xN = (2.0f * pt.x);
    float yN = 0.0f;
    float zN = (2 * pt.z);

    return glm::normalize(glm::vec3{ xN, yN, zN});
}

void Cylinder::makeSlopeTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight) {

    glm::vec3 n_tl = slopeNorm(topLeft);
    glm::vec3 n_tr = slopeNorm(topRight);
    glm::vec3 n_bl = slopeNorm(bottomLeft);
    glm::vec3 n_br = slopeNorm(bottomRight);

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n_tl);
    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData, n_bl);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n_br);
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData, n_tl);
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData, n_br);
    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData, n_tr);
}


void Cylinder::makeSlopeSlice(float currentTheta, float nextTheta){
    // Task 9: create a single sloped face using your make
    //         tile function(s)
    // Note: think about how param 1 comes into play here!

    // base iteration

    float yStep = 1.0f / m_param1;
    float currenty = 0 * yStep;
    float nexty = 1 * yStep;

    float radius = 0.5f;

    for (int i = 0; i < m_param1; ++i) {
        glm::vec3 tl(radius * glm::cos(currentTheta), -0.5f + nexty, radius * glm::sin(currentTheta));
        glm::vec3 tr(radius * glm::cos(nextTheta), -0.5f + nexty, radius * glm::sin(nextTheta));
        glm::vec3 bl(radius * glm::cos(currentTheta), -0.5f + currenty, radius * glm::sin(currentTheta));
        glm::vec3 br(radius * glm::cos(nextTheta), -0.5f + currenty, radius * glm::sin(nextTheta));

        makeSlopeTile(tr, tl, br, bl);

        currenty = nexty;
        nexty += yStep;
    }

}


void Cylinder::setVertexData() {
    // TODO for Project 5: Lights, Camera
    float thetaStep = glm::radians(360.f / m_param2);
    float currenttheta = 0 * thetaStep;
    float nexttheta = 1 * thetaStep;

    while (currenttheta < glm::radians(360.f)) {
        makeSlopeSlice(currenttheta, nexttheta);
        makeCapSlice(currenttheta, nexttheta);

        currenttheta = nexttheta;
        nexttheta += thetaStep;
    }
}

// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Cylinder::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}