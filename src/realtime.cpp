#include "realtime.h"
#include <cmath>

#include <QCoreApplication>
#include <QMouseEvent>
#include <QKeyEvent>
#include <iostream>

#define TINYOBJLOADER_IMPLEMENTATION
#include "utils/tiny_obj_loader.h"

#include "raytracer/src/raytracer/raytracer.h"
#include "raytracer/src/raytracer/raytracescene.h"
#include "raytracer/src/utils/rgba.h"

//helper stuff
void Realtime::uniform_mat(std::string name, glm::mat4 actual_matrix, GLuint shader) {
    GLint loc = glGetUniformLocation(shader, name.c_str());
    glUniformMatrix4fv(loc, 1, GL_FALSE, &actual_matrix[0][0]);
}

void Realtime::uniform_vec(std::string name, glm::vec4 actual_vec, GLuint shader) {
    GLint loc = glGetUniformLocation(shader, name.c_str());
    glUniform4fv(loc, 1, &actual_vec[0]);
}

void Realtime::uniform_vec4(std::string name, std::vector<glm::vec4> actual_vec, GLuint shader) {
    GLint loc = glGetUniformLocation(shader, name.c_str());
    glUniform4fv(loc, static_cast<GLsizei>(actual_vec.size()), &actual_vec[0][0]);
}

void Realtime::uniform_vecf(std::string name, std::vector<float> actual_vec, GLuint shader) {
    GLint loc = glGetUniformLocation(shader, name.c_str());
    glUniform1fv(loc, static_cast<GLsizei>(actual_vec.size()), &actual_vec[0]);
}

void Realtime::uniform_float(std::string name, float actual_float, GLuint shader) {
    GLint loc = glGetUniformLocation(shader, name.c_str());
    glUniform1f(loc, actual_float);
}
glm::vec3 Realtime::lerp(const glm::vec3 &A, const glm::vec3 &B, float u){
    return (1.0f - u) * A + u * B;
}
glm::vec3 Realtime::evalBezier(const glm::vec3 &P0, const glm::vec3 &C1, const glm::vec3 &C2, const glm::vec3 &P3, float t){
    float u = 1.0f - t;
    return u*u*u * P0 + 3.0f * u * u * t * C1 + 3.0f * u * t * t * C2 + t*t*t * P3;
}

glm::mat4 Realtime::rodrigues(float theta, glm::vec3 axis) {

    float omc = 1.0f - std::cos(theta);
    float c = std::cos(theta);
    float s = std::sin(theta);
    float xy = axis[0] * axis[1];
    float xz = axis[0] * axis[2];
    float yz = axis[1] * axis[2];

    return glm::mat4(
        c + (axis[0] * axis[0]) * omc,
        xy * omc + axis[2] * s,
        xz * omc - axis[1] * s,
        0.0f,

        xy * omc - (axis[2] * s),
        c + (axis[1] * axis[1]) * omc,
        yz * omc + axis[0] * s,
        0.0f,

        xz * omc + axis[1] * s,
        yz * omc - axis[0] * s,
        c + (axis[2] * axis[2]) * omc,
        0.0f,

        0.0f, 0.0f, 0.0f, 1.0f
    );
}


void Realtime::obj_shape_data_make(std::vector<GLfloat>& shape_info, std::vector<glm::vec3>& vertices, std::vector<glm::vec2>& uv_coors, glm::vec3 normal, int vert_indx, int uv_indx, glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess, bool texture) {
    shape_info.push_back(vertices.at(vert_indx).x);
    shape_info.push_back(vertices.at(vert_indx).y);
    shape_info.push_back(vertices.at(vert_indx).z);
    shape_info.push_back(normal.x);
    shape_info.push_back(normal.y);
    shape_info.push_back(normal.z);

    bool yes_texture = texture;

    if (uv_indx == -1) {
        shape_info.push_back(0.0f); // if no texture, pushback 0 -> prob not ideal, fix later
        shape_info.push_back(0.0f);
        yes_texture = false;
    } else {
        shape_info.push_back(uv_coors.at(uv_indx).x); // UV'S FOR TEXTURES
        shape_info.push_back(uv_coors.at(uv_indx).y);
    }

    shape_info.push_back(ambient[0]); // LIGHTING INFO
    shape_info.push_back(ambient[1]);
    shape_info.push_back(ambient[2]);

    shape_info.push_back(diffuse[0]);
    shape_info.push_back(diffuse[1]);
    shape_info.push_back(diffuse[2]);

    shape_info.push_back(specular[0]);
    shape_info.push_back(specular[1]);
    shape_info.push_back(specular[2]);

    shape_info.push_back(shininess);
    if (yes_texture) {
        shape_info.push_back(1.0f);
    } else {
        shape_info.push_back(0.0f);
    }

}

void Realtime::obj_vbo_vao(std::vector<GLfloat> shape_info, GLuint& m_vbo, GLuint& m_vao) {
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * shape_info.size(), shape_info.data(), GL_STATIC_DRAW);
    
    glGenVertexArrays(1, &m_vao);
    glBindVertexArray(m_vao);

    glEnableVertexAttribArray(0); //vert
    glEnableVertexAttribArray(1); //norm
    glEnableVertexAttribArray(2); //uv
    glEnableVertexAttribArray(3); //ambient
    glEnableVertexAttribArray(4); //diffuse
    glEnableVertexAttribArray(5); //specular
    glEnableVertexAttribArray(6); //shiny
    glEnableVertexAttribArray(7); //bool on do texture

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(0));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(3 * sizeof(GLfloat)));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(6 * sizeof(GLfloat)));
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(8 * sizeof(GLfloat)));
    glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(11 * sizeof(GLfloat)));
    glVertexAttribPointer(5, 3, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(14 * sizeof(GLfloat)));
    glVertexAttribPointer(6, 1, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(17 * sizeof(GLfloat)));
    glVertexAttribPointer(7, 1, GL_FLOAT, GL_FALSE, 19 * sizeof(GLfloat), reinterpret_cast<void*>(18 * sizeof(GLfloat)));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

}


void Realtime::vbo_vao(std::vector<GLfloat> shape_info, GLuint& m_vbo, GLuint& m_vao) {
    glGenBuffers(1, &m_vbo);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    // vbo_info_shape = m_vbo;
    glBufferData(GL_ARRAY_BUFFER, sizeof(GLfloat) * shape_info.size(), shape_info.data(), GL_STATIC_DRAW);
    glGenVertexArrays(1, &m_vao);
    // vao_info_shape = m_vao;
    glBindVertexArray(m_vao);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), reinterpret_cast<void*>(0));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), reinterpret_cast<void*>(3 * sizeof(GLfloat)));

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// deleting vao/vbo
void Realtime::delete_v(GLuint& vbo, GLuint& vao) {
    if (vbo != 0) {
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
        vao = 0;
        vbo = 0;
    }
}

//stuff for obj parser
void Realtime::obj_prep() {
    tinyobj::ObjReader* objreader = new tinyobj::ObjReader();

    bool ran = objreader->ParseFromFile(settings.sceneFilePath, tinyobj::ObjReaderConfig());
    if (!ran) {
        return;
    }

    tinyobj::attrib_t obj_attrib = objreader->GetAttrib();

    shape_info.clear();

    std::vector<tinyobj::material_t> material_attrib = objreader->GetMaterials(); // GET MATERIALS !!!

    std::vector<glm::vec3> vertices;
    std::vector<glm::vec2> uv_coors;

    for (int i = 0; i < obj_attrib.vertices.size(); i += 3) {
        vertices.emplace_back(obj_attrib.vertices[i], obj_attrib.vertices[i+1], obj_attrib.vertices[i+2]);
    }

    for (int j = 0; j < obj_attrib.texcoords.size(); j += 2) {
        uv_coors.emplace_back(obj_attrib.texcoords[j], obj_attrib.texcoords[j+1]);
    }

    for (auto shape : objreader->GetShapes()) {
        for (int i = 0; i < shape.mesh.indices.size(); i += 3) {

            int material_indx = shape.mesh.material_ids[i / 3]; // materials are per-face

            glm::vec3 ambient_obj(1.0f, 0.0f, 0.0f);
            glm::vec3 diffuse_obj(1.0f, 0.0f, 0.0f);
            glm::vec3 specular_obj(0.0f);
            float shininess = 1.0f;

            bool should_do_texture = false;

            if (material_indx >= 0 && material_indx < static_cast<int>(material_attrib.size())) {
                should_do_texture = !material_attrib[material_indx].diffuse_texname.empty();

                ambient_obj = glm::vec3(material_attrib[material_indx].ambient[0], material_attrib[material_indx].ambient[1], material_attrib[material_indx].ambient[2]);
                diffuse_obj = glm::vec3(material_attrib[material_indx].diffuse[0], material_attrib[material_indx].diffuse[1], material_attrib[material_indx].diffuse[2]);
                specular_obj = glm::vec3(material_attrib[material_indx].specular[0], material_attrib[material_indx].specular[1], material_attrib[material_indx].specular[2]);

                shininess = material_attrib[material_indx].shininess;
            }

            int vert_indx1 = shape.mesh.indices[i].vertex_index; // first vertex
            int vert_indx2 = shape.mesh.indices[i+1].vertex_index; // second vertex
            int vert_indx3 = shape.mesh.indices[i+2].vertex_index; // third vertex

            int uv_indx1 = shape.mesh.indices[i].texcoord_index; // uv indx
            int uv_indx2 = shape.mesh.indices[i+1].texcoord_index;
            int uv_indx3 = shape.mesh.indices[i+2].texcoord_index;


            glm::vec3 normal = glm::normalize(glm::cross((vertices.at(vert_indx2) - vertices.at(vert_indx1)), vertices.at(vert_indx3) - vertices.at(vert_indx1)));

            // first vertex
            obj_shape_data_make(shape_info, vertices, uv_coors, normal, vert_indx1, uv_indx1, ambient_obj, diffuse_obj, specular_obj, shininess, should_do_texture);

            
            // next vertex
            obj_shape_data_make(shape_info, vertices, uv_coors, normal, vert_indx2, uv_indx2, ambient_obj, diffuse_obj, specular_obj, shininess, should_do_texture);

            // third vertex
            obj_shape_data_make(shape_info, vertices, uv_coors, normal, vert_indx3, uv_indx3, ambient_obj, diffuse_obj, specular_obj, shininess, should_do_texture);
        }
    }

    delete_v(vbo_obj, vao_obj);
    obj_vbo_vao(shape_info, vbo_obj, vao_obj);
    vv_info.obj_size = shape_info.size();
}

// generating tesselations for each shape
void Realtime::tesselation() {

    bool fill_cube = true;
    bool fill_cone = true;
    bool fill_cyl = true;
    bool fill_sphere = true;

    delete_v(vbo_cone, vao_cone);
    delete_v(vbo_cube, vao_cube);
    delete_v(vbo_cyl, vao_cyl);
    delete_v(vbo_sphere, vao_sphere);

    // shape_info.resize(metaData.shapes.size());
    for (const auto& shape : metaData.shapes) {

        if (shape.primitive.type == PrimitiveType::PRIMITIVE_CUBE) {
            if (fill_cube == false) {
                continue;
            } else {
                Cube* cube = new Cube();
                shape_info = cube->updateParams(m_p1);

                vbo_vao(shape_info, vbo_cube, vao_cube);
                vv_info.cube_size = shape_info.size();

                fill_cube = false;
            }
        }
        if (shape.primitive.type == PrimitiveType::PRIMITIVE_CONE) {
            if (fill_cone == false) {
                continue;
            } else {
                Cone* cone = new Cone();
                shape_info = cone->updateParams(m_p1, m_p2);

                vbo_vao(shape_info, vbo_cone, vao_cone);
                vv_info.cone_size = shape_info.size();

                fill_cone = false;
            }
        }
        if (shape.primitive.type == PrimitiveType::PRIMITIVE_CYLINDER) {
            if (fill_cyl == false) {
                continue;
            } else {
                Cylinder* cylinder = new Cylinder();
                shape_info = cylinder->updateParams(m_p1, m_p2);

                vbo_vao(shape_info, vbo_cyl, vao_cyl);
                vv_info.cyl_size = shape_info.size();

                fill_cyl = false;
            }
        }
        if (shape.primitive.type == PrimitiveType::PRIMITIVE_SPHERE) {
            if (fill_sphere == false) {
                continue;
            } else {
                Sphere* sphere = new Sphere();
                shape_info = sphere->updateParams(m_p1, m_p2);

                vbo_vao(shape_info, vbo_sphere, vao_sphere);
                vv_info.sphere_size = shape_info.size();
                m_sphereVertexCount = vv_info.sphere_size / 6;

                fill_sphere = false;
            }
        }

        if (!fill_cube && !fill_cone && !fill_cyl && !fill_sphere) {
            return;
        }
    }
}


// FOR RAYTRACER ONLY -> IGNORE FOR REALTIME !!!
void Realtime::render_scene(std::string filePath) {

    QImage image = QImage(width(), height(), QImage::Format_RGBX8888);
    image.fill(Qt::black);
    raytracer::RGBA *data = reinterpret_cast<raytracer::RGBA *>(image.bits());

    raytracer::RayTracer::Config rtConfig{};
    rtConfig.enableReflection = true;
    rtConfig.enableShadow = true;

    raytracer::RayTracer raytracer{ rtConfig };


    raytracer::RenderData rayData;
    bool success = raytracer::SceneParser::parse(settings.sceneFilePath, rayData, false);

    if (!success) {
        std::cerr << "Error loading scene: \"" << settings.sceneFilePath << "\"" << std::endl;
        return;
    }

    rayData.cameraData.look = metaData.cameraData.look;
    rayData.cameraData.up = metaData.cameraData.up;
    rayData.cameraData.pos = metaData.cameraData.pos;

    raytracer::RayTraceScene rtScene{ width(), height(), rayData};

    // Note that we're passing `data` as a pointer (to its first element)
    // Recall from Lab 1 that you can access its elements like this: `data[i]`
    raytracer.render(data, rtScene);

    QString qFilePath = QString::fromStdString(filePath);

    // Saving the image
    success = image.save(qFilePath);
    if (!success) {
        success = image.save(qFilePath, "PNG");
    }
    if (success) {
        std::cout << "Saved rendered image to \"" << filePath << "\"" << std::endl;
    } else {
        std::cerr << "Error: failed to save image to \"" << filePath << "\"" << std::endl;
    }
}


// ================== Rendering the Scene!

Realtime::Realtime(QWidget *parent)
    : QOpenGLWidget(parent)
{
    m_prev_mouse_pos = glm::vec2(size().width()/2, size().height()/2);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    m_keyMap[Qt::Key_W]       = false;
    m_keyMap[Qt::Key_A]       = false;
    m_keyMap[Qt::Key_S]       = false;
    m_keyMap[Qt::Key_D]       = false;
    m_keyMap[Qt::Key_Control] = false;
    m_keyMap[Qt::Key_Space]   = false;

    // If you must use this function, do not edit anything above this
}

void Realtime::finish() {
    killTimer(m_timer);
    this->makeCurrent();

    // Students: anything requiring OpenGL calls when the program exits should be done here
    glDeleteProgram(m_shader);
    delete_v(vbo_cone, vao_cone);
    delete_v(vbo_cube, vao_cube);
    delete_v(vbo_cyl, vao_cyl);
    delete_v(vbo_sphere, vao_sphere);
    delete_v(vbo_obj, vao_obj);

    glDeleteProgram(m_depth_shader);
    glDeleteProgram(m_render_depth_shader);
    glDeleteProgram(m_occlusion_shader);
    glDeleteProgram(m_crep_shader);

    glDeleteFramebuffers(1, &m_depthFBO);
    glDeleteFramebuffers(1, &m_occlusionFBO);
    glDeleteFramebuffers(1, &m_sceneFBO);

    glDeleteRenderbuffers(1, &m_scene_renderbuffer);
    glDeleteRenderbuffers(1, &m_occlusion_renderbuffer);

    glDeleteTextures(1, &m_occlusion_texture);
    glDeleteTextures(1, &m_scene_texture);

    glDeleteTextures(static_cast<GLsizei>(light_depth_maps.size()), light_depth_maps.data());
    light_depth_maps.clear();

    glDeleteProgram(m_particleShader);
    m_particleSystem.cleanUp();
    m_post.deleteGL();
    
    this->doneCurrent();
}

void Realtime::initializeGL() {
    m_devicePixelRatio = this->devicePixelRatio();

    m_timer = startTimer(1000/60);
    m_elapsedTimer.start();

    // Initializing GL.
    // GLEW (GL Extension Wrangler) provides access to OpenGL functions.
    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        std::cerr << "Error while initializing GL: " << glewGetErrorString(err) << std::endl;
    }
    std::cout << "Initialized GL: Version " << glewGetString(GLEW_VERSION) << std::endl;

    // Allows OpenGL to draw objects appropriately on top of one another
    glEnable(GL_DEPTH_TEST);
    // Tells OpenGL to only draw the front face
    glEnable(GL_CULL_FACE);
    // Tells OpenGL how big the screen is
    glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    // Students: anything requiring OpenGL calls when the program starts should be done here

    // figure out how to pass metaData
    m_shader = ShaderLoader::createShaderProgram(":/resources/shaders/default.vert", ":/resources/shaders/default.frag");

    m_depth_shader = ShaderLoader::createShaderProgram(":/resources/shaders/depth.vert", ":/resources/shaders/depth.frag");

    m_render_depth_shader = ShaderLoader::createShaderProgram(":/resources/shaders/render_depth.vert", ":/resources/shaders/render_depth.frag");

    m_occlusion_shader = ShaderLoader::createShaderProgram(":/resources/shaders/occlusion.vert", ":/resources/shaders/occlusion.frag");

    m_crep_shader = ShaderLoader::createShaderProgram(":/resources/shaders/crep.vert", ":/resources/shaders/crep.frag");
    // particle shader setup
    m_particleShader = ShaderLoader::createShaderProgram(":/resources/shaders/particle.vert", ":/resources/shaders/particle.frag");

    glUseProgram(m_render_depth_shader);

    glGenFramebuffers(1, &m_depthFBO);
    glGenFramebuffers(1, &m_occlusionFBO);
    glGenFramebuffers(1, &m_sceneFBO);

    // FULL SCREEN QUAD FOR DEPTH TEST AND CREP RAYS
    if (do_depth_test || do_crep_rays) {
        std::vector<GLfloat> fullscreen_quad_data =
        { //     POSITIONS    //
            -1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,
            -1.0f, -1.0f, 0.0f,
            0.0f, 0.0f,
            1.0f, -1.0f, 0.0f,
            1.0f, 0.0f,
            1.0f,  1.0f, 0.0f,
            1.0f, 1.0f,
            -1.0f,  1.0f, 0.0f,
            0.0f, 1.0f,
            1.0f, -1.0f, 0.0f,
            1.0f, 0.0f
        };

        glGenBuffers(1, &m_fullscreen_vbo);
        glBindBuffer(GL_ARRAY_BUFFER, m_fullscreen_vbo);
        glBufferData(GL_ARRAY_BUFFER, fullscreen_quad_data.size()*sizeof(GLfloat), fullscreen_quad_data.data(), GL_STATIC_DRAW);
        glGenVertexArrays(1, &m_fullscreen_vao);
        glBindVertexArray(m_fullscreen_vao);

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), nullptr);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(GLfloat), reinterpret_cast<void*>(3 * sizeof(GLfloat)));

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindVertexArray(0);
    }
    // Initialize particle settings
    // m_particleSystem.setInitialVelocity(0.5f);
    // m_particleSystem.setAcceleration(-9.81);
    // m_particleSystem.setOpacity(0.15);

    m_post.initGL(size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);

    glUseProgram(0);
}

void Realtime::paintGL() { // multiple passes: depth passes for depth maps -> single depth test case -> occlusion mask -> render normally on sceneFBO -> blend occlusion mask + scene FBO -> normals shadows (!depth and !crep)
    // Students: anything requiring OpenGL calls every frame should be done here

    if (m_metaData_loaded == false) {
        return;
    }

    GLint screenFBO;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &screenFBO);

    // DEPTH PASS(ES):
    glDisable(GL_BLEND);
    glUseProgram(m_depth_shader);
    int i = 0;
    for (GLuint single_map : light_depth_maps) {
        glBindFramebuffer(GL_FRAMEBUFFER, m_depthFBO);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, single_map, 0);
        glDrawBuffer(GL_NONE);
        glReadBuffer(GL_NONE);

        glViewport(0, 0, m_depthmap_width, m_depthmap_height);
        glClear(GL_DEPTH_BUFFER_BIT);

        // PAINT THE FUCKING THING
        uniform_mat("lightSpaceMatrix", light_matrices[i], m_depth_shader);

        drawDepthShapes(light_matrices[i], m_depth_shader);
        glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
        i++;
    }
    glUseProgram(0);

    // OCCLUSION MASK PASS -> use 2nd fbo (m_occlusionFBO)

    if (do_crep_rays) {
        glUseProgram(m_occlusion_shader);
        glBindFramebuffer(GL_FRAMEBUFFER, m_occlusionFBO);
        // glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject()); // -> FOR RENDERING OCCLUSION MASK ONLY (DEBUG PURPOSES)
        glViewport(0, 0, m_occlusion_width, m_occlusion_height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(m_crep_indx));
        glBindTexture(GL_TEXTURE_2D, light_depth_maps[m_crep_indx]);

        GLint occlude_loc = glGetUniformLocation(m_occlusion_shader, "shadow");
        glUniform1i(occlude_loc, m_crep_indx);
        uniform_mat("lightSpaceMatrix", light_matrices[m_crep_indx], m_occlusion_shader);
        uniform_vec("light_pos", m_crep_pos, m_occlusion_shader);

        // PAINT FUCKING OCCLUSION
        drawDepthShapes(glm::mat4(1.0f), m_occlusion_shader);

        glBindTexture(GL_TEXTURE_2D, 0);
        glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
        glUseProgram(0);


    // RENDER EVERYTHING AS A TEXTURE ON SCENEFBO (not viewed since on sceneFBO)

        glUseProgram(m_shader);
        glBindFramebuffer(GL_FRAMEBUFFER, m_sceneFBO);
        glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_BLEND); glDepthMask(GL_TRUE);
        // glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        GLint shadow_slots[8] = {0, 1, 2, 3, 4, 5, 6, 7};
        GLint shadow_loc = glGetUniformLocation(m_shader, "shadowmap");
        glUniform1iv(shadow_loc, 8, shadow_slots);

        GLint light_mat_loc = glGetUniformLocation(m_shader, "lightMatrices");

        GLsizei matrixCount = static_cast<GLsizei>(
            std::min(light_matrices.size(), size_t(8))
            );

        if (matrixCount > 0) {
            glUniformMatrix4fv(
                light_mat_loc,
                matrixCount,
                GL_FALSE,
                &light_matrices[0][0][0]
                );
        }
        drawShapes(m_shader);
        m_particleSystem.renderParticles(m_particleShader, vao_sphere, m_camera.getViewMatrix(), m_camera.getProjectionMatrix(), vv_info.sphere_size / 6);
        // m_particleSystem.renderParticles(m_particleShader, vao_sphere, m_camera.getViewMatrix(), m_camera.getProjectionMatrix(), m_sphereVertexCount); // cindy: moved this here

        glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
        glUseProgram(0);
        glBindFramebuffer(GL_FRAMEBUFFER, defaultFramebufferObject());
        glViewport(0, 0,
                   size().width() * m_devicePixelRatio,
                   size().height() * m_devicePixelRatio);

    // CREP RENDER + BLEND

        glDisable(GL_BLEND);
        glDisable(GL_DEPTH_TEST);

        m_post.bindSceneFramebuffer(); // draw scene & rays into the HDR framebuffer


        glUseProgram(m_crep_shader);
        glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);
        // glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glBindVertexArray(m_fullscreen_vao);

        glActiveTexture(GL_TEXTURE8);
        glBindTexture(GL_TEXTURE_2D, m_occlusion_texture);

        glActiveTexture(GL_TEXTURE9);
        glBindTexture(GL_TEXTURE_2D, m_scene_texture);

        uniform_float("exposure", m_exposure, m_crep_shader);
        uniform_float("decay", m_decay, m_crep_shader);
        uniform_float("density", m_density, m_crep_shader);
        uniform_float("weight", m_weight, m_crep_shader);

        GLint sample_num_loc = glGetUniformLocation(m_crep_shader, "sample_num");
        glUniform1i(sample_num_loc, m_sample_num);

        GLint oc_mask_loc = glGetUniformLocation(m_crep_shader, "occlusion");
        glUniform1i(oc_mask_loc, 8);

        GLint scene_loc = glGetUniformLocation(m_crep_shader, "scene");
        glUniform1i(scene_loc, 9);

        glm::vec2 light_screen_val = lightPosInScreen(m_crep_pos, m_camera);
        GLint light_screen_loc = glGetUniformLocation(m_crep_shader, "light_screen_pos");
        glUniform2fv(light_screen_loc, 1, &light_screen_val[0]);

        //draw
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);

        glUseProgram(0);
        glEnable(GL_DEPTH_TEST);
     }


    // ACTUAL SHADOWS (without crep rays or depth test)
    if (!do_crep_rays && !do_depth_test) {
        m_post.bindSceneFramebuffer(); //  into HDR

        // Explicitly restore the default framebuffer and rendering state

        glViewport(0, 0, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio);
        glEnable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);
        glDepthMask(GL_TRUE);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glUseProgram(m_shader);

        GLint shadow_slots[8] = {0, 1, 2, 3, 4, 5, 6, 7};
        GLint shadow_loc = glGetUniformLocation(m_shader, "shadowmap");
        glUniform1iv(shadow_loc, 8, shadow_slots);

        GLint light_mat_loc = glGetUniformLocation(m_shader, "lightMatrices");
        glUniformMatrix4fv(light_mat_loc, 8, GL_FALSE, &light_matrices[0][0][0]);

        drawShapes(m_shader);

        glUseProgram(0);
        // m_particleSystem.renderParticles(m_particleShader, vao_sphere, m_camera.getViewMatrix(), m_camera.getProjectionMatrix(), m_sphereVertexCount);
        m_particleSystem.renderParticles(m_particleShader, vao_sphere, m_camera.getViewMatrix(),m_camera.getProjectionMatrix(), vv_info.sphere_size / 6);
    }

    // render particles last
    // m_particleSystem.renderParticles(m_particleShader, vao_sphere, m_camera.getViewMatrix(), m_camera.getProjectionMatrix(), m_sphereVertexCount);

    // bloom + tone map last onto the screen
    if (!do_depth_test) {
        m_post.drawToScreen(screenFBO, m_toneMapMode, m_toneExposure, do_bloom, m_bloomThreshold, m_blurAmount);
    }
}


void Realtime::drawDepthShapes(glm::mat4 lightmatrix, GLuint shader) {

    for (const auto& shape : metaData.shapes) {

        uniform_mat("model", shape.ctm, shader);
        glm::mat4 MVP_with_model = m_camera.getVP() * shape.ctm;
        uniform_mat("MVP", MVP_with_model, shader);

        switch (shape.primitive.type) {
            case PrimitiveType::PRIMITIVE_CUBE: {
                glBindVertexArray(vao_cube);
                glDrawArrays(GL_TRIANGLES, 0, vv_info.cube_size / 6);
                break;
            }
            case PrimitiveType::PRIMITIVE_CONE: {
                glBindVertexArray(vao_cone);
                glDrawArrays(GL_TRIANGLES, 0, vv_info.cone_size / 6);
                break;
            }
            case PrimitiveType::PRIMITIVE_CYLINDER: {
                glBindVertexArray(vao_cyl);
                glDrawArrays(GL_TRIANGLES, 0, vv_info.cyl_size / 6);
                break;
            }
            case PrimitiveType::PRIMITIVE_SPHERE: {
                glBindVertexArray(vao_sphere);
                glDrawArrays(GL_TRIANGLES, 0, vv_info.sphere_size / 6);
                break;
            }
        }

        glBindVertexArray(0);
    }
}


// USING PHONG ILLUMINATION
void Realtime::drawShapes(GLuint shader) {

    glm::vec4 cam_pos = m_camera.getInverseView() * glm::vec4(0, 0, 0, 1);
    uniform_vec("cam_poss", cam_pos, shader);

    if (vao_obj != 0) { // FOR OBJ SCENE
        // uniform_float("ka", 0.2f, shader);
        // uniform_float("ks", 0.5f, shader);
        // uniform_float("kd", 0.5f, shader);

        uniform_vecf("light_type", { 1.0f }, shader);

        uniform_vec4("light_color", { glm::vec4(1.0f, 1.0f, 1.0f, 0.0f) }, shader);
        uniform_vec4("light_pos", { glm::vec4(1.0f, 1.0f, 1.0f, 0.0f) }, shader);
        uniform_vec4("lightdir", { glm::vec4(0.0f, -1.0f, 0.0f, 0.0f) }, shader);
        uniform_vec4("attenuation", { glm::vec4(1.0f, 1.0f, 1.0f, 0.0f) }, shader);
        uniform_vecf("penumbra", { 1.0f }, shader);
        uniform_vecf("angle", { 1.0f }, shader);

        GLint light_loc = glGetUniformLocation(shader, "light_count");
        glUniform1i(light_loc, 1);

        // SEND IN THE HARDCODED LIGHTS HERE ^^

        // uniform_vec("ambient", glm::vec4(0.5f, 0.5f, 0.5f, 0.0f), shader);
        // uniform_vec("diffuse", glm::vec4(1.0f, 1.0f, 1.0f, 0.0f), shader);
        // uniform_vec("specular", glm::vec4(1.0f, 1.0f, 1.0f, 0.0f), shader);
        // uniform_float("shiny", 15.0f, shader);
        uniform_mat("m_model", glm::mat4(1.0f), shader);

        uniform_mat("MVP", m_camera.getVP(), shader); // ctm is just (1,1,1,0)
        // just MVP cause for obj there's no ctm aka model

        glBindVertexArray(vao_obj);
        glDrawArrays(GL_TRIANGLES, 0, vv_info.obj_size / 19);

        glBindVertexArray(0);

    } else { // FOR JSON FILE WITH PRIMITIVES SCENE

        uniform_float("ka", metaData.globalData.ka, shader);
        uniform_float("ks", metaData.globalData.ks, shader);
        uniform_float("kd", metaData.globalData.kd, shader);

        std::vector<float> penumbras;
        std::vector<float> angles;
        std::vector<glm::vec4> lightpos;
        std::vector<glm::vec4> lightdir;
        std::vector<glm::vec4> fatt;
        std::vector<glm::vec4> lightcol;
        std::vector<float> lighttype;

        for (const auto& light : metaData.lights) {

            lightcol.push_back(m_lightIntensity * light.color); // cindy: light intensity needed to get bright colors
            lightpos.push_back(light.pos);
            lightdir.push_back(light.dir);
            fatt.push_back(glm::vec4(light.function, 0.0f));
            penumbras.push_back(light.penumbra);
            angles.push_back(light.angle);

            switch (light.type) {
                case LightType::LIGHT_POINT:
                    lighttype.push_back(0.0f);
                    break;
                case LightType::LIGHT_DIRECTIONAL:
                    lighttype.push_back(1.0f);
                    break;
                case LightType::LIGHT_SPOT:
                    lighttype.push_back(2.0f);
                    break;
            }
        }

        uniform_vec4("light_color", lightcol, shader);
        uniform_vecf("light_type", lighttype, shader);
        uniform_vec4("light_pos", lightpos, shader);
        uniform_vec4("lightdir", lightdir, shader);
        uniform_vec4("attenuation", fatt, shader);
        uniform_vecf("penumbra", penumbras, shader);
        uniform_vecf("angle", angles, shader);

        GLint light_loc = glGetUniformLocation(shader, "light_count");
        glUniform1i(light_loc, (int)metaData.lights.size());

        size_t i = 0;
        for (GLuint single_map : light_depth_maps) {
            glActiveTexture(GL_TEXTURE0 + static_cast<GLenum>(i));
            glBindTexture(GL_TEXTURE_2D, single_map);
            i++;
        }

        for (const auto& shape : metaData.shapes) {
            uniform_vec("ambient", shape.primitive.material.cAmbient, shader);
            uniform_vec("diffuse", shape.primitive.material.cDiffuse, shader);
            uniform_vec("specular", shape.primitive.material.cSpecular, shader);
            uniform_float("shiny", shape.primitive.material.shininess, shader);
            uniform_mat("m_model", shape.ctm, shader);

            glm::mat4 MVP_with_model = m_camera.getVP() * shape.ctm;
            uniform_mat("MVP", MVP_with_model, shader);

            switch (shape.primitive.type) {
                case PrimitiveType::PRIMITIVE_CUBE: {
                    glBindVertexArray(vao_cube);
                    glDrawArrays(GL_TRIANGLES, 0, vv_info.cube_size / 6);
                    break;
                }
                case PrimitiveType::PRIMITIVE_CONE: {
                    glBindVertexArray(vao_cone);
                    glDrawArrays(GL_TRIANGLES, 0, vv_info.cone_size / 6);
                    break;
                }
                case PrimitiveType::PRIMITIVE_CYLINDER: {
                    glBindVertexArray(vao_cyl);
                    glDrawArrays(GL_TRIANGLES, 0, vv_info.cyl_size / 6);
                    break;
                }
                case PrimitiveType::PRIMITIVE_SPHERE: {
                    glBindVertexArray(vao_sphere);
                    glDrawArrays(GL_TRIANGLES, 0, vv_info.sphere_size / 6);
                    break;
                }
            }

            glBindVertexArray(0);
        }
    }
}


void Realtime::resizeGL(int w, int h) {
    m_devicePixelRatio = this->devicePixelRatio(); // in case the window moved to a different screen
    int pixelW = size().width() * m_devicePixelRatio;
    int pixelH = size().height() * m_devicePixelRatio;
    glViewport(0, 0, pixelW, pixelH);

    // update the projection for the new window shape
    m_camera.setAspectRatio(w, h);
    if (m_metaData_loaded) {
        m_camera.setMatrix(metaData.cameraData);
    }

    // shadow maps are a fixed size, so they stay as they are
    // only the crep framebuffers depend on the window size
    if (do_crep_rays) {
        glDeleteTextures(1, &m_occlusion_texture);
        glDeleteTextures(1, &m_scene_texture);
        glDeleteRenderbuffers(1, &m_occlusion_renderbuffer);
        glDeleteRenderbuffers(1, &m_scene_renderbuffer);

        m_occlusion_width = pixelW / 2;
        m_occlusion_height = pixelH / 2;
        makeCrepFBO(m_occlusion_texture, m_occlusionFBO, m_occlusion_width, m_occlusion_height, GL_TEXTURE8, defaultFramebufferObject(), m_occlusion_renderbuffer);
        makeCrepFBO(m_scene_texture, m_sceneFBO, pixelW, pixelH, GL_TEXTURE9, defaultFramebufferObject(), m_scene_renderbuffer);
    }

    m_post.resize(pixelW, pixelH);
}

void Realtime::sceneChanged() {

    makeCurrent();

    m_camera = Camera();
    m_camera.setAspectRatio(width(), height());
    delete_v(vbo_obj, vao_obj);

    if (settings.sceneFilePath.ends_with(".obj")) { // OBJ STUFF
         SceneCameraData fake_obj_data = {glm::vec4(45.60, 13.9, -25.12, 1.0f), glm::vec4(1.0f, 0.0f, 0.0f, 0.0f), glm::vec4(0.0f, 1.0f, 0.0f, 0.0f), glm::radians(30.0f), 0.0f, 0.0f};
        metaData.cameraData = fake_obj_data;
        m_metaData_loaded = true;
        m_camera.setMatrix(fake_obj_data);
        metaData.lights = std::vector<SceneLightData>{{0, LightType::LIGHT_DIRECTIONAL, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), glm::vec3(0.5f, 0.5f, 0.5f), glm::vec4(0.0f, 0.0f, 0.0f, 0.0f), glm::vec4(1.0f, -4.0f, 1.0f, 0.0f), 0.0f, 0.0f, 0.0f, 0.0f},
        {1, LightType::LIGHT_SPOT, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f), glm::vec3(0.5f, 0.0f, 0.0f), glm::vec4(67.8f, 17.2f, 17.6f, 1.0f), glm::vec4(0.0f, -1.0f, 0.0f, 0.0f), 0.349f, 0.698f, 0.0f, 0.0f}
    
    
    
    
    
    
    }; // HARDCODE LIGHTS HERE

        Sphere* sphere = new Sphere(); // SPHERE FOR PARTICLE SYSTEM
        shape_info = sphere->updateParams(m_p1, m_p2);

        vbo_vao(shape_info, vbo_sphere, vao_sphere);
        vv_info.sphere_size = shape_info.size();

        obj_prep();
    } else {

    bool success = SceneParser::parse(settings.sceneFilePath, metaData);
    if (!success) {
        return;
    }
    m_metaData_loaded = true;
    m_camera.setMatrix(metaData.cameraData);
    // set keyframes given for camera path
    m_camera.setKeyframes(metaData.cameraKeyframes);
    tesselation();
    }

    if (!light_depth_maps.empty()) {
        glDeleteTextures(static_cast<GLsizei>(light_depth_maps.size()), light_depth_maps.data());
    }

    light_depth_maps.clear();
    light_matrices.clear();
    m_crep_indx = 100; // 100 is an arbitrary value (just needs to be bigger than 7)

    size_t i = 0;
    for (const auto& light : metaData.lights) {
        GLuint depth_map = 0;

        makeDepth(depth_map, i, m_depthmap_width, m_depthmap_height);

        light_depth_maps.push_back(depth_map);
        light_matrices.push_back(calculateLightMatrix(light, m_camera));

        if (light.crep) {
            m_crep_indx = i;
            m_crep_pos = light.pos;

            if (light.type == LightType::LIGHT_DIRECTIONAL) {
                glm::vec3 new_pos = glm::vec3( 0.0f, 0.0f,  0.0f) - (5.0f * glm::normalize(glm::vec3(light.dir)));

                m_crep_pos = glm::vec4(new_pos, 1.0f);
            }

        }

        i++;
    }
    // CREP RAYS ARE HARD CODED IN INSTEAD OF THROUGH JSON FILE - EMBER
    if (!metaData.lights.empty() && m_crep_indx == 100) {
        m_crep_indx = 0;
        m_crep_pos = metaData.lights[0].pos;
        if (metaData.lights[0].type == LightType::LIGHT_DIRECTIONAL) {
            glm::vec3 new_pos = glm::vec3( 0.0f, 0.0f,  0.0f) -5.0f * glm::normalize(glm::vec3(metaData.lights[0].dir));
            m_crep_pos = glm::vec4(new_pos, 1.0f);
        }
    }

    glDeleteTextures(1, &m_occlusion_texture);
    glDeleteTextures(1, &m_scene_texture);
    glDeleteRenderbuffers(1, &m_occlusion_renderbuffer);
    glDeleteRenderbuffers(1, &m_scene_renderbuffer);

    // SINCE CREP RAYS ARE HARD CODED IN IF STATEMENT IS LEFT OUT - EMBER
//    if (m_crep_indx != 100) {
        m_occlusion_width = (size().width() * m_devicePixelRatio) / 2;
        m_occlusion_height = (size().height() * m_devicePixelRatio) / 2;

        makeCrepFBO(m_occlusion_texture, m_occlusionFBO, m_occlusion_width, m_occlusion_height, GL_TEXTURE8, defaultFramebufferObject(), m_occlusion_renderbuffer); // makes occlusionfbo and occlusiontexture

        makeCrepFBO(m_scene_texture, m_sceneFBO, size().width() * m_devicePixelRatio, size().height() * m_devicePixelRatio, GL_TEXTURE9, defaultFramebufferObject(), m_scene_renderbuffer); // makes scenefbo and scenetexture
        GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
//    }
   //     do_crep_rays = (m_crep_indx != 100);
        m_totalTime = 0;
    update(); // asks for a PaintGL() call to occur
}

void Realtime::settingsChanged() {
// update param?
    makeCurrent();
    bool p_change = false;

    if (m_p1 != settings.shapeParameter1) {
        m_p1 = settings.shapeParameter1;
        tesselation();
        p_change = true;
    }
    if (m_p2 != settings.shapeParameter2) {
        m_p2 = settings.shapeParameter2;
        tesselation();
        p_change = true;
    }

    if (m_metaData_loaded == true && p_change == false) {
        m_camera.setMatrix(metaData.cameraData);
    }

    update(); // asks for a PaintGL() call to occur
}

// ================== Camera Movement!

void Realtime::keyPressEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = true;

    // cindy: demo toggles for the video
    // B = bloom on/off, T = tone mapping off (clamp) <-> exposure
    if (!event->isAutoRepeat()) {
        if (event->key() == Qt::Key_B) {
            do_bloom = !do_bloom;
            std::cout << "bloom " << (do_bloom ? "on" : "off") << std::endl;
        }
        if (event->key() == Qt::Key_T) {
            m_toneMapMode = (m_toneMapMode == 0) ? 2 : 0;
            std::cout << "tone map mode " << m_toneMapMode << std::endl;
        }
    }
}

void Realtime::keyReleaseEvent(QKeyEvent *event) {
    m_keyMap[Qt::Key(event->key())] = false;
}

void Realtime::mousePressEvent(QMouseEvent *event) {
    if (event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = true;
        m_prev_mouse_pos = glm::vec2(event->position().x(), event->position().y());
    }
}

void Realtime::mouseReleaseEvent(QMouseEvent *event) {
    if (!event->buttons().testFlag(Qt::LeftButton)) {
        m_mouseDown = false;
    }
}

void Realtime::mouseMoveEvent(QMouseEvent *event) {
    if (m_mouseDown) {
        int posX = event->position().x();
        int posY = event->position().y();
        float deltaX = posX - m_prev_mouse_pos.x;
        float deltaY = posY - m_prev_mouse_pos.y;
        m_prev_mouse_pos = glm::vec2(posX, posY);
        float sensitivity = 0.005f;

        // Use deltaX and deltaY here to rotate

        if (m_mouseDown == true) {

            metaData.cameraData.look = rodrigues(-deltaX * sensitivity, glm::vec3(0.0f, 1.0f, 0.0f)) * metaData.cameraData.look;
            metaData.cameraData.up = rodrigues(-deltaX * sensitivity, glm::vec3(0.0f, 1.0f, 0.0f)) * metaData.cameraData.up;

            glm::vec3 cross = glm::normalize(glm::cross(glm::vec3(metaData.cameraData.look), glm::vec3(metaData.cameraData.up)));

            metaData.cameraData.up = rodrigues(-deltaY * sensitivity, cross) * metaData.cameraData.up;
            metaData.cameraData.look = rodrigues(-deltaY * sensitivity, cross) * metaData.cameraData.look;

            m_camera.setMatrix(metaData.cameraData);
        }

        update(); // asks for a PaintGL() call to occur
    }
}

// POTENTIAL FUTURE ADD IN (i have it working in my proj 6 but haven't moved it over here yet bc i think it's unneccessary)
void Realtime::setCameraPathLooping(bool loop) {
    m_loopCameraPath = loop;

    // Restart the camera animation when the setting changes
    m_totalTime = 0.0f;
    m_cameraPathFinished = false;
}

void Realtime::timerEvent(QTimerEvent *event) {
    int elapsedms   = m_elapsedTimer.elapsed();
    float deltaTime = elapsedms * 0.001f;
    m_totalTime += deltaTime;

    // Particle drip spawning implementation
    static float dripTimer = 0.0f;
    dripTimer += deltaTime;
    if (dripTimer >= 2.5f){ // spawn every 2.5 seconds;
        int numParticles = 1 + (rand() % 2); // spawn up to 3 droplets
        for (int i = 0; i < numParticles; i++){
            m_particleSystem.spawnParticle();
        }
        dripTimer = 0.0f;
    }
    m_particleSystem.updateParticles(deltaTime);
    m_elapsedTimer.restart();

    // camera path timing & implementation
    float distance = 5.0f * deltaTime;
    const auto& keyframes = m_camera.getKeyframes();
    // only if camera path is necessary
    if (keyframes.size() >= 2 && !m_cameraPathFinished){
        float startTime = keyframes.front().time;
        float endTime = keyframes.back().time;
        float duration = endTime - startTime;
        float animTime; // time in path
        // will only go until keyframes are done
        //if (m_loopCameraPath){
        animTime = startTime + std::fmod(m_totalTime, duration);
    //}
       // else {
            // animTime = std::min(startTime + m_totalTime , endTime);// }
        if (!m_loopCameraPath && m_totalTime >= duration){m_cameraPathFinished = true;}

        glm::vec3 currentPos;
        glm::vec3 currentLook;
        if (m_cameraPathFinished){
            // key camera at final key frame
            currentPos = keyframes.back().position;
            currentLook = keyframes.back().lookAt;
        } else {
            // find which keyframe segment animTime falls into
            int segment = 0;
            for (int i = 0; i < keyframes.size() - 1; ++i){
                if (animTime >= keyframes[i].time && animTime <= keyframes[i + 1].time){
                    segment = static_cast<int>(i);
                    break;
                }
            }

            // normal t within the segment's duration
            float segStart = keyframes[segment].time;
            float segEnd = keyframes[segment + 1].time;
            float t = (animTime - segStart) / (segEnd - segStart);

            // idenify surrounding keyframes
            int prevIdx = std::max(segment - 1, 0);
            int nextIdx = std::min(segment + 2, static_cast<int>(keyframes.size() - 1));

            // initialize the 4 keyframes
            const auto &K_prev = keyframes[prevIdx];
            const auto &K0 = keyframes[segment];
            const auto &K1 = keyframes[segment + 1];
            const auto &K_next = keyframes[nextIdx];

            // buckley's time ratio
            float dt_left = (segment > 0) ? (K0.time - K_prev.time) : (K1.time - K0.time);
            float dt_right = K1.time - K0.time;
            float PR_i = dt_right / dt_left;

            // C1_i for position & lookAt with linear interp.
            glm::vec3 R_pos = lerp(K_prev.position, K0.position, 1.0f + PR_i);
            glm::vec3 T_pos = lerp(R_pos, K1.position, 0.5f);
            glm::vec3 posC1 = lerp(K0.position, T_pos, 1.0f / 3.0f);

            glm::vec3 R_look = lerp(K_prev.lookAt, K0.lookAt, 1.0f + PR_i);
            glm::vec3 T_look = lerp(R_look, K1.lookAt, 0.5f);
            glm::vec3 lookC1 = lerp(K0.lookAt, T_look, 1.0f / 3.0f);

            // C2_i is calculated using C1 of the next segment
            float dt_next = (segment + 2 < keyframes.size()) ? (K_next.time - K1.time) : dt_right;
            float PR_next = dt_next / dt_right;

            glm::vec3 R_next_pos = lerp(K0.position, K1.position, 1.0f + PR_i);
            glm::vec3 T_next_pos = lerp(R_next_pos, K_next.position, 0.5f);
            glm::vec3 posC2 = lerp(K1.position, T_next_pos, 1.0f / 3.0f);

            glm::vec3 R_next_look = lerp(K0.lookAt, K1.lookAt, 1.0f + PR_i);
            glm::vec3 T_next_look = lerp(R_next_look, K_next.lookAt, 0.5f);
            glm::vec3 lookC1_next = lerp(K1.lookAt, T_next_look, 1.0f / 3.0f);
            glm::vec3 lookC2 = lerp(K1.lookAt, lookC1_next, -1.0f / PR_next); // reflected dir

            // eval w Bezier curves
            currentPos = evalBezier(K0.position, posC1, posC2, K1.position, t);
            currentLook = evalBezier(K0.lookAt, lookC1, lookC2, K1.lookAt, t);
        }
        glm::vec3 lookDir = currentLook - currentPos;
        m_camera.setCameraView(currentPos, lookDir);
    }

    // Use deltaTime and m_keyMap here to move around

    if (m_keyMap[Qt::Key_W] == true) {
        metaData.cameraData.pos += 5.0f * deltaTime * normalize(metaData.cameraData.look);
        m_camera.setMatrix(metaData.cameraData);
    }
    if (m_keyMap[Qt::Key_S] == true) {
        metaData.cameraData.pos -= 5.0f * deltaTime * normalize(metaData.cameraData.look);
        m_camera.setMatrix(metaData.cameraData);
    }
    if (m_keyMap[Qt::Key_D] == true) {
        glm::vec3 direction = glm::cross(glm::vec3(metaData.cameraData.look), glm::vec3(metaData.cameraData.up));
        metaData.cameraData.pos += 5.0f * deltaTime * normalize(glm::vec4(direction, 0.0f));
        m_camera.setMatrix(metaData.cameraData);
    }
    if (m_keyMap[Qt::Key_A] == true) {
        glm::vec3 direction = glm::cross(glm::vec3(metaData.cameraData.look), glm::vec3(metaData.cameraData.up));
        metaData.cameraData.pos -= 5.0f * deltaTime * normalize(glm::vec4(direction, 0.0f));
        m_camera.setMatrix(metaData.cameraData);
    }
    if (m_keyMap[Qt::Key_Control] == true) {
        metaData.cameraData.pos += 5.0f * deltaTime * normalize(glm::vec4(0.0f, -1.0f, 0.0f, 0.0f));
        m_camera.setMatrix(metaData.cameraData);
    }
    if (m_keyMap[Qt::Key_Space] == true) {
        metaData.cameraData.pos += 5.0f * deltaTime * normalize(glm::vec4(0.0f, 1.0f, 0.0f, 0.0f));
        m_camera.setMatrix(metaData.cameraData);
    }

    update(); // asks for a PaintGL() call to occur
}



// DO NOT EDIT
void Realtime::saveViewportImage(std::string filePath) {
    // Make sure we have the right context and everything has been drawn
    makeCurrent();

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    int fixedWidth = viewport[2];
    int fixedHeight = viewport[3];

    // Create Frame Buffer
    GLuint fbo;
    glGenFramebuffers(1, &fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);

    // Create a color attachment texture
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, fixedWidth, fixedHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);

    // Optional: Create a depth buffer if your rendering uses depth testing
    GLuint rbo;
    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, fixedWidth, fixedHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rbo);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "Error: Framebuffer is not complete!" << std::endl;
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        return;
    }

    // Render to the FBO
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
    glViewport(0, 0, fixedWidth, fixedHeight);

    // Clear and render your scene here
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    paintGL();

    // Read pixels from framebuffer
    std::vector<unsigned char> pixels(fixedWidth * fixedHeight * 3);
    glReadPixels(0, 0, fixedWidth, fixedHeight, GL_RGB, GL_UNSIGNED_BYTE, pixels.data());

    // Unbind the framebuffer to return to default rendering to the screen
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // Convert to QImage
    QImage image(pixels.data(), fixedWidth, fixedHeight, QImage::Format_RGB888);
    QImage flippedImage = image.mirrored(); // Flip the image vertically

    // Save to file using Qt
    QString qFilePath = QString::fromStdString(filePath);
    if (!flippedImage.save(qFilePath)) {
        std::cerr << "Failed to save image to " << filePath << std::endl;
    }

    // Clean up
    glDeleteTextures(1, &texture);
    glDeleteRenderbuffers(1, &rbo);
    glDeleteFramebuffers(1, &fbo);
}
