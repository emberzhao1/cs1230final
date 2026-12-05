#include "sphere.h"

std::vector<GLfloat> Sphere::updateParams(int param1, int param2) {
    m_vertexData = std::vector<GLfloat>();
    m_param1 = param1;
    m_param2 = param2;
    makeSphere();
    return m_vertexData;
}

void Sphere::makeTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight) {

    glm::vec3 n_tl = glm::normalize(2.0f * topLeft);
    glm::vec3 n_tr = glm::normalize(2.0f * topRight);
    glm::vec3 n_bl = glm::normalize(2.0f * bottomLeft);
    glm::vec3 n_br = glm::normalize(2.0f * bottomRight);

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

void Sphere::makeWedge(float currentTheta, float nextTheta) {

    float phiStep = glm::radians(180.f / m_param1);
    float currentphi = 0 * phiStep;
    float nextphi = 1 * phiStep;

    while (currentphi < glm::radians(180.f)) {
        glm::vec3 tl(0.5f * float(glm::sin(currentphi)) * float(glm::cos(currentTheta)), 0.5f * float(glm::cos(currentphi)), -0.5f * float(glm::sin(currentphi)) * float(glm::sin(currentTheta)));
        glm::vec3 tr(0.5f * float(glm::sin(nextphi)) * float(glm::cos(currentTheta)), 0.5f * float(glm::cos(nextphi)), -0.5f * float(glm::sin(nextphi)) * float(glm::sin(currentTheta)));
        glm::vec3 bl(0.5f * float(glm::sin(currentphi)) * float(glm::cos(nextTheta)), 0.5f * float(glm::cos(currentphi)), -0.5f * float(glm::sin(currentphi)) * float(glm::sin(nextTheta)));
        glm::vec3 br(0.5f * float(glm::sin(nextphi)) * float(glm::cos(nextTheta)), 0.5f * float(glm::cos(nextphi)), -0.5f * float(glm::sin(nextphi)) * float(glm::sin(nextTheta)));
        makeTile(tr, tl, br, bl);

        currentphi = nextphi;
        nextphi += phiStep;
    }
}

void Sphere::makeSphere() {

    float thetaStep = glm::radians(360.f / m_param2);
    float currenttheta = 0 * thetaStep;
    float nexttheta = 1 * thetaStep;

    while (currenttheta < glm::radians(360.f)) {
        makeWedge(currenttheta, nexttheta);
        currenttheta = nexttheta;
        nexttheta += thetaStep;
    }
}


void Sphere::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
