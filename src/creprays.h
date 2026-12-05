#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "camera.h"


glm::vec2 lightPosInScreen(glm::vec4 light_pos, Camera camera);

void makeCrepFBO(GLuint& m_occlusion_texture, GLuint& m_occlusionFBO, float m_occlusion_width, float m_occlusion_height, GLenum texture_slot, GLuint default_fbo, GLuint& m_fbo_renderbuffer);