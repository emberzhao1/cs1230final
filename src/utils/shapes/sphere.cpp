#include "sphere.h"

void Sphere::updateParams(int param1, int param2) {
    m_vertexData = std::vector<float>();
    m_param1 = param1;
    m_param2 = param2;
    setVertexData();
}

void Sphere::makeTile(glm::vec3 topLeft,
                      glm::vec3 topRight,
                      glm::vec3 bottomLeft,
                      glm::vec3 bottomRight) {
    // Task 5: Implement the makeTile() function for a Sphere
    // Note: this function is very similar to the makeTile() function for Cube,
    //       but the normals are calculated in a different way!

    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData,glm::normalize(topLeft));
    insertVec3(m_vertexData, bottomLeft);
    insertVec3(m_vertexData,glm::normalize(bottomLeft));
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData,glm::normalize(bottomRight));


    insertVec3(m_vertexData, topRight);
    insertVec3(m_vertexData,glm::normalize(topRight));
    insertVec3(m_vertexData, topLeft);
    insertVec3(m_vertexData,glm::normalize(topLeft));
    insertVec3(m_vertexData, bottomRight);
    insertVec3(m_vertexData,glm::normalize(bottomRight));

}

void Sphere::makeWedge(float currentTheta, float nextTheta) {
    // Task 6: create a single wedge of the sphere using the
    //         makeTile() function you implemented in Task 5
    // Note: think about how param 1 comes into play here!
    float phi = glm::radians(180.0f)/static_cast<float>(m_param1);

    for (int i = 0; i < m_param1; i++){
        float currentPhi = i * phi;
        float nextPhi =  (i + 1) * phi;

        float r = 0.5f;
        glm::vec3 subTopLeft = glm::vec3(r * glm::sin(currentPhi) * glm::cos(currentTheta),
                                         r * glm::cos(currentPhi),
                                         -r * glm::sin(currentPhi) * glm::sin(currentTheta));
        glm::vec3 subTopRight = glm::vec3(r * glm::sin(currentPhi) * glm::cos(nextTheta),
                                          r * glm::cos(currentPhi),
                                          -r * glm::sin(currentPhi) * glm::sin(nextTheta));
        glm::vec3 subBottomLeft = glm::vec3(r * glm::sin(nextPhi) * glm::cos(currentTheta),
                                            r * glm::cos(nextPhi),
                                            -r * glm::sin(nextPhi) * glm::sin(currentTheta));
        glm::vec3 subBottomRight = glm::vec3(r * glm::sin(nextPhi) * glm::cos(nextTheta),
                                             r * glm::cos(nextPhi),
                                             -r * glm::sin(nextPhi) * glm::sin(nextTheta));

        makeTile(subTopLeft, subTopRight, subBottomLeft, subBottomRight);
    }
}

void Sphere::makeSphere() {
    // Task 7: create a full sphere using the makeWedge() function you
    //         implemented in Task 6
    // Note: think about how param 2 comes into play here!
    float theta = glm::radians(360.0f)/static_cast<float>(m_param2);
    for (int i = 0; i < m_param2; i++){
        float currentTheta = i * theta;
        float nextTheta = (i + 1) * theta;

        makeWedge(currentTheta, nextTheta);
    }
}

void Sphere::setVertexData() {
    m_param1 = std::max(2, m_param1);
    m_param2 = std::max(2, m_param2);
    // Uncomment these lines to make a wedge for Task 6, then comment them out for Task 7:

    // float thetaStep = glm::radians(360.f / m_param2);
    // float currentTheta = 0 * thetaStep;
    // float nextTheta = 1 * thetaStep;
    // makeWedge(currentTheta, nextTheta);

    // Uncomment these lines to make sphere for Task 7:

    makeSphere();
}

// Inserts a glm::vec3 into a vector of floats.
// This will come in handy if you want to take advantage of vectors to build your shape!
void Sphere::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
