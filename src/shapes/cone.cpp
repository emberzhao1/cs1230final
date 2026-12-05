#include "cone.h"

std::vector<GLfloat> Cone::updateParams(int param1, int param2) {
    m_vertexData = std::vector<GLfloat>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
    return m_vertexData;
}

void Cone::makeCapTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight) {
                        
    glm::vec3 n(0.0f, -1.0f, 0.0f);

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


void Cone::makeCapSlice(float currentTheta, float nextTheta){

    // float yStep = 0.5f / m_param1;
    // float currenty = 0 * yStep;
    // float nexty = 1 * yStep;

    float r_step = 0.5f / m_param1;
    float cur_r = 0.5f;
    float next_r = cur_r - r_step;

    while (cur_r > 0.0f) {

    glm::vec3 tl(next_r * glm::cos(currentTheta), -0.5f, next_r * glm::sin(currentTheta));
    glm::vec3 tr(next_r * glm::cos(nextTheta), -0.5f, next_r * glm::sin(nextTheta));
    glm::vec3 bl(cur_r * glm::cos(currentTheta), -0.5f, cur_r * glm::sin(currentTheta));
    glm::vec3 br(cur_r * glm::cos(nextTheta), -0.5f, cur_r * glm::sin(nextTheta));
    makeCapTile(tl, tr, bl, br);

    cur_r = next_r;
    next_r -= r_step;
    }
}

glm::vec3 Cone::slopeNorm(glm::vec3& pt) {
    float xN = (2.0f * pt.x);
    float yN = -(1.f/4.f) * (2.f * pt.y - 1.f);
    float zN = (2 * pt.z);

    return glm::normalize(glm::vec3{ xN, yN, zN});
}

void Cone::makeSlopeTile(glm::vec3 topLeft,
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

void Cone::makeSlopeSlice(float currentTheta, float nextTheta){

    float yStep = 1.0f / m_param1;
    float currenty = 0 * yStep;
    float nexty = 1 * yStep;

    float r_step = 0.5f / m_param1;
    float cur_r = 0.5f;
    float next_r = cur_r - r_step;

    glm::vec3 basel(0.5f * glm::cos(currentTheta), -0.5f + currenty, 0.5f * glm::sin(currentTheta));
    glm::vec3 baser(0.5f * glm::cos(nextTheta), -0.5f + currenty, 0.5f * glm::sin(nextTheta));

    glm::vec3 tip = (slopeNorm(baser) + slopeNorm(basel)) / 2.0f;

    while (currenty < 1.0f - yStep) {

        glm::vec3 tl(next_r * glm::cos(currentTheta), -0.5f + nexty, next_r * glm::sin(currentTheta));
        glm::vec3 tr(next_r * glm::cos(nextTheta), -0.5f + nexty, next_r * glm::sin(nextTheta));
        glm::vec3 bl(cur_r * glm::cos(currentTheta), -0.5f + currenty, cur_r * glm::sin(currentTheta));
        glm::vec3 br(cur_r * glm::cos(nextTheta), -0.5f + currenty, cur_r * glm::sin(nextTheta));

        makeSlopeTile(tr, tl, br, bl);

        currenty = nexty;
        nexty += yStep;

        cur_r = next_r;
        next_r -= r_step;
    }

    glm::vec3 bl(cur_r * glm::cos(currentTheta), -0.5f + currenty, cur_r * glm::sin(currentTheta));
    glm::vec3 br(cur_r * glm::cos(nextTheta), -0.5f + currenty, cur_r * glm::sin(nextTheta));

    glm::vec3 n_bl = slopeNorm(bl);
    glm::vec3 n_br = slopeNorm(br);

    insertVec3(m_vertexData, glm::vec3(0.0f, 0.5f, 0.0f));
    insertVec3(m_vertexData, tip);
    insertVec3(m_vertexData, br);
    insertVec3(m_vertexData, n_br);
    insertVec3(m_vertexData, bl);
    insertVec3(m_vertexData, n_bl);

}

void Cone::setVertexData() {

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

void Cone::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
