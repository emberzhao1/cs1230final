#include "cube.h"

std::vector<GLfloat> Cube::updateParams(int param1) {
    m_vertexData = std::vector<GLfloat>();
    m_param1 = param1;
    setVertexData();
    return m_vertexData;
}

void Cube::makeTile(glm::vec3 topLeft,
                    glm::vec3 topRight,
                    glm::vec3 bottomLeft,
                    glm::vec3 bottomRight) {

    glm::vec3 vec1 = topLeft - topRight;
    glm::vec3 vec2 = topLeft - bottomLeft;

    glm::vec3 n = glm::normalize(-glm::cross(vec1, vec2));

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

void Cube::makeFace(glm::vec3 topLeft,
                    glm::vec3 topRight,
                    glm::vec3 bottomLeft,
                    glm::vec3 bottomRight) {

    glm::vec3 offset_h = (topRight - topLeft) / float(m_param1);
    glm::vec3 offset_v = (bottomLeft - topLeft) / float(m_param1);
    glm::vec3 new_tl;
    glm::vec3 new_tr;
    glm::vec3 new_bl;
    glm::vec3 new_br;

    for (int i = 0.0f; i < m_param1; ++i) {
        for (int j = 0.0f; j < m_param1; ++j) {
            new_tl = topLeft + float(i) * offset_v + float(j)*offset_h;
            new_tr = (topLeft + offset_h) + float(i) * offset_v + float(j)*offset_h;
            new_bl = (topLeft + offset_v) + float(i) * offset_v + float(j)*offset_h;
            new_br = (topLeft + offset_v + offset_h) + float(i) * offset_v + float(j)*offset_h;
            makeTile(new_tl, new_tr, new_bl, new_br);
        }
    }


}

void Cube::setVertexData() {

    makeFace(glm::vec3(-0.5f,  0.5f, 0.5f),
             glm::vec3( 0.5f,  0.5f, 0.5f),
             glm::vec3(-0.5f, -0.5f, 0.5f),
             glm::vec3( 0.5f, -0.5f, 0.5f));

    makeFace(glm::vec3(0.5f,  0.5f, -0.5f),
             glm::vec3(-0.5f,  0.5f, -0.5f),
             glm::vec3(0.5f, -0.5f, -0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f));

// make all 6 sides of the cube
    makeFace(glm::vec3(-0.5f,  0.5f, 0.5f),
             glm::vec3(-0.5f,  -0.5f, 0.5f),
             glm::vec3(-0.5f, 0.5f, -0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f));

    makeFace(glm::vec3(0.5f,  -0.5f, 0.5f),
             glm::vec3(0.5f,  0.5f, 0.5f),
             glm::vec3(0.5f, -0.5f, -0.5f),
             glm::vec3(0.5f, 0.5f, -0.5f));

    makeFace(glm::vec3(0.5f,  -0.5f, 0.5f),
             glm::vec3(0.5f,  -0.5f, -0.5f),
             glm::vec3(-0.5f, -0.5f, 0.5f),
             glm::vec3(-0.5f, -0.5f, -0.5f));

    makeFace(glm::vec3(0.5f,  0.5f, -0.5f),
             glm::vec3(0.5f,  0.5f, 0.5f),
             glm::vec3(-0.5f, 0.5f, -0.5f),
             glm::vec3(-0.5f, 0.5f, 0.5f));
}

void Cube::insertVec3(std::vector<float> &data, glm::vec3 v) {
    data.push_back(v.x);
    data.push_back(v.y);
    data.push_back(v.z);
}
