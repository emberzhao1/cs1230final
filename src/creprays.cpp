#include "creprays.h"



// function for light position to screen space pos

glm::vec2 lightPosInScreen(glm::vec4 light_pos, Camera camera) {
    // world rn -> camera -> clip -> perspective divide, viewport transform

    light_pos = camera.getVP() * light_pos;
    glm::vec3 light_ndc = glm::vec3(light_pos) / light_pos.w;

    return glm::vec2((light_ndc.x + 1.0f) * 0.5f, (light_ndc.y + 1.0f) * 0.5f);

//     return glm::vec2(((light_ndc.x + 1.0f) * 0.5f) * viewport_width, ((light_ndc.y + 1.0f) * 0.5f) * viewport_height); -> WRONG I THINK
}


void makeCrepFBO(GLuint& m_occlusion_texture, GLuint& m_occlusionFBO, float m_occlusion_width, float m_occlusion_height, GLenum texture_slot, GLuint default_fbo, GLuint& m_fbo_renderbuffer) {
    glGenTextures(1, &m_occlusion_texture);
    glActiveTexture(texture_slot);
    glBindTexture(GL_TEXTURE_2D, m_occlusion_texture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, m_occlusion_width, m_occlusion_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
   
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
   
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenRenderbuffers(1, &m_fbo_renderbuffer);
    glBindRenderbuffer(GL_RENDERBUFFER, m_fbo_renderbuffer);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, m_occlusion_width, m_occlusion_height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glBindFramebuffer(GL_FRAMEBUFFER, m_occlusionFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_occlusion_texture, 0);

    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_fbo_renderbuffer);

    glBindFramebuffer(GL_FRAMEBUFFER, default_fbo);

}