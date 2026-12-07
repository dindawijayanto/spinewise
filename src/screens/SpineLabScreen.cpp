#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "screens/SpineLabScreen.h"
#include <tiny_obj_loader.h>
#include <algorithm>
#include <limits>
#include <vector>
#include "core/App.h"
#include "render/Lighting.h"
#include "ui/CommonUI.h"
#include "ui/SpineParamsPanel.h"
#include "ui/EducationPanel.h"

#include <glad/gl.h>
#include <glm/ext/matrix_transform.hpp>
#include <imgui.h>
#include <iostream>

#include "core/AssetPath.h"

void SpineLabScreen::initCubeMesh()
{
    // Interleaved: position (3 floats) + normal (3 floats)
    const float vertices[] = {
        // Back face (-Z)
        -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
         0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
         0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
        -0.5f, -0.5f, -0.5f,   0.0f,  0.0f, -1.0f,
        -0.5f,  0.5f, -0.5f,   0.0f,  0.0f, -1.0f,

        // Front face (+Z)
        -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
         0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
        -0.5f,  0.5f,  0.5f,   0.0f,  0.0f,  1.0f,
        -0.5f, -0.5f,  0.5f,   0.0f,  0.0f,  1.0f,

        // Left face (-X)
        -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,  -1.0f,  0.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,  -1.0f,  0.0f,  0.0f,

        // Right face (+X)
         0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,
         0.5f,  0.5f, -0.5f,   1.0f,  0.0f,  0.0f,
         0.5f, -0.5f, -0.5f,   1.0f,  0.0f,  0.0f,
         0.5f,  0.5f,  0.5f,   1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  0.5f,   1.0f,  0.0f,  0.0f,

        // Bottom face (-Y)
        -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,
         0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,
         0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f,  0.5f,   0.0f, -1.0f,  0.0f,
        -0.5f, -0.5f, -0.5f,   0.0f, -1.0f,  0.0f,

        // Top face (+Y)
        -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,
         0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f, -0.5f,   0.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  0.5f,   0.0f,  1.0f,  0.0f
    };

    glGenVertexArrays(1, &m_cubeVAO);
    glGenBuffers(1, &m_cubeVBO);

    glBindVertexArray(m_cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    constexpr GLsizei stride = 6 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    glDisableVertexAttribArray(1);

    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void SpineLabScreen::onEnter(){
    initCubeMesh();
    initVertebraMesh();
    try
    {
        m_shader = std::make_unique<Shader>(resolveAssetPath("shaders/basic.vert"),
                                            resolveAssetPath("shaders/basic.frag"));
    }
    catch (const std::exception& e)
    {
        m_shader.reset();
        std::cerr << "SpineLabScreen: failed to load shaders: " << e.what() << '\n';
    }

    m_camera.reset();
    m_camera.zoom(-15.0f);
    m_cameraInput.reset();
}

bool SpineLabScreen::loadVertebraOBJ(const std::string& objPath){
    tinyobj::ObjReaderConfig readerConfig;
    readerConfig.triangulate = true;
    readerConfig.mtl_search_path = "assets/models/";

    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(objPath, readerConfig)) {
        return false;
    }

    const auto& attrib = reader.GetAttrib();
    const auto& shapes = reader.GetShapes();
    if (attrib.vertices.empty() || shapes.empty()) {
        return false;
    }

    // Hitung bounding box agar mesh OBJ otomatis dinormalisasi ke ukuran 1x1x1 di pusat (0,0,0)
    glm::vec3 rawMin(std::numeric_limits<float>::max());
    glm::vec3 rawMax(std::numeric_limits<float>::lowest());
    for (size_t i = 0; i + 2 < attrib.vertices.size(); i += 3)
    {
        glm::vec3 p(attrib.vertices[i], attrib.vertices[i + 1], attrib.vertices[i + 2]);
        rawMin = glm::min(rawMin, p);
        rawMax = glm::max(rawMax, p);
    }

    const glm::vec3 rawCenter = 0.5f * (rawMin + rawMax);
    const glm::vec3 rawExtent = rawMax - rawMin;
    const float maxAxis = std::max({ rawExtent.x, rawExtent.y, rawExtent.z, 0.0001f });
    const float normScale = 1.0f / maxAxis;

    // Layout interleaved sesuai basic.vert: pos (3 floats) + normal (3 floats)
    std::vector<float> data;
    for (const auto& shape : shapes){
        size_t indexOffset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); ++f)
        {
            const size_t fv = static_cast<size_t>(shape.mesh.num_face_vertices[f]);
            if (fv != 3)
            {
                indexOffset += fv;
                continue;
            }

            glm::vec3 pos[3]{};
            glm::vec3 norm[3]{};
            bool hasNormals = true;

            for (size_t v = 0; v < 3; ++v){
                const tinyobj::index_t idx = shape.mesh.indices[indexOffset + v];
                const size_t vIdx = static_cast<size_t>(3 * idx.vertex_index);
                pos[v] = (glm::vec3(attrib.vertices[vIdx], attrib.vertices[vIdx + 1], attrib.vertices[vIdx + 2]) - rawCenter) * normScale;

                if (idx.normal_index >= 0 && static_cast<size_t>(3 * idx.normal_index + 2) < attrib.normals.size()){
                    const size_t nIdx = static_cast<size_t>(3 * idx.normal_index);
                    norm[v] = glm::normalize(glm::vec3(attrib.normals[nIdx], attrib.normals[nIdx + 1], attrib.normals[nIdx + 2]));
                }
                else
                {
                    hasNormals = false;
                }
            }

            if (!hasNormals) {
                const glm::vec3 crossN = glm::cross(pos[1] - pos[0], pos[2] - pos[0]);
                const glm::vec3 faceN = (glm::length(crossN) > 1e-6f) ? glm::normalize(crossN) : glm::vec3(0.0f, 1.0f, 0.0f);
                norm[0] = norm[1] = norm[2] = faceN;
            }

            for (size_t v = 0; v < 3; ++v)
            {
                data.push_back(pos[v].x);  data.push_back(pos[v].y);  data.push_back(pos[v].z);
                data.push_back(norm[v].x); data.push_back(norm[v].y); data.push_back(norm[v].z);
            }
            indexOffset += fv;
        }
    }

    if (data.empty()) return false;

    m_vertebraVertexCount = static_cast<int>(data.size() / 6);

    glGenVertexArrays(1, &m_vertebraVAO);
    glGenBuffers(1, &m_vertebraVBO);
    glBindVertexArray(m_vertebraVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertebraVBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(float)), data.data(), GL_STATIC_DRAW);

    constexpr GLsizei stride = 6 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);

    return true;
}

void SpineLabScreen::initFallbackVertebraMesh()
{
    // Helper menambah 1 kotak (posisi + normal) ke vector vertices
    std::vector<float> data;
    auto addBox = [&data](glm::vec3 center, glm::vec3 half)
        {
            const glm::vec3 n[6] = {
                { 0,0,-1 },{ 0,0,1 },{ -1,0,0 },{ 1,0,0 },{ 0,-1,0 },{ 0,1,0 }
            };
            const float raw[6][18] = {
                { -1,-1,-1,  1, 1,-1,  1,-1,-1,   1, 1,-1, -1,-1,-1, -1, 1,-1 },
                { -1,-1, 1,  1,-1, 1,  1, 1, 1,   1, 1, 1, -1, 1, 1, -1,-1, 1 },
                { -1, 1, 1, -1, 1,-1, -1,-1,-1,  -1,-1,-1, -1,-1, 1, -1, 1, 1 },
                { 1, 1, 1,  1,-1,-1,  1, 1,-1,   1,-1,-1,  1, 1, 1,  1,-1, 1 },
                { -1,-1,-1,  1,-1,-1,  1,-1, 1,   1,-1, 1, -1,-1, 1, -1,-1,-1 },
                { -1, 1,-1,  1, 1, 1,  1, 1,-1,   1, 1, 1, -1, 1,-1, -1, 1, 1 }
            };
            for (int f = 0; f < 6; ++f)
            {
                for (int v = 0; v < 6; ++v)
                {
                    data.push_back(center.x + raw[f][v * 3 + 0] * half.x);
                    data.push_back(center.y + raw[f][v * 3 + 1] * half.y);
                    data.push_back(center.z + raw[f][v * 3 + 2] * half.z);
                    data.push_back(n[f].x);
                    data.push_back(n[f].y);
                    data.push_back(n[f].z);
                }
            }
        };

    // Bentuk anatomis vertebra: badan tulang + prosesus transversus + prosesus spinosus (belakang)
    addBox(glm::vec3(0.0f, 0.0f, -0.08f), glm::vec3(0.42f, 0.48f, 0.34f)); // Vertebral body
    addBox(glm::vec3(0.0f, 0.05f, 0.36f), glm::vec3(0.10f, 0.24f, 0.28f)); // Spinous process
    addBox(glm::vec3(0.0f, 0.05f, 0.16f), glm::vec3(0.65f, 0.16f, 0.10f)); // Transverse processes

    m_vertebraVertexCount = static_cast<int>(data.size() / 6);

    glGenVertexArrays(1, &m_vertebraVAO);
    glGenBuffers(1, &m_vertebraVBO);
    glBindVertexArray(m_vertebraVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_vertebraVBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(data.size() * sizeof(float)), data.data(), GL_STATIC_DRAW);

    constexpr GLsizei stride = 6 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
}

void SpineLabScreen::initVertebraMesh()
{
    bool loaded = false;
    try
    {
        loaded = loadVertebraOBJ(resolveAssetPath("assets/models/vertebra.obj"));
    }
    catch (const std::exception&)
    {
        loaded = false;
    }

    if (!loaded)
    {
        std::cout << "SpineLabScreen: assets/models/vertebra.obj tidak ditemukan, pakai mesh anatomis fallback.\n";
        initFallbackVertebraMesh();
    }
}

void SpineLabScreen::onExit()
{
    if (m_vertebraVAO) { glDeleteVertexArrays(1, &m_vertebraVAO); m_vertebraVAO = 0; }
    if (m_vertebraVBO) { glDeleteBuffers(1, &m_vertebraVBO);  m_vertebraVBO = 0; }
}

void SpineLabScreen::update(float dt)
{
    m_camera.update(dt);

    const Spinewise::SpineController& spine = m_app.spine();
    m_highlightState = Spinewise::SpineHighlightEvaluator::evaluate(
        spine.params(), spine.vertebrae(), m_highlightParams);

    const int w = m_app.framebufferWidth();
    const int h = m_app.framebufferHeight();

    const float viewW = (m_comparisonMode == ComparisonMode::SideBySide)
                        ? static_cast<float>(w) * 0.5f
                        : static_cast<float>(w);
    if (h > 0)
    {
        m_camera.setAspectRatio(viewW / static_cast<float>(h));
    }

    m_cameraInput.update(m_app.window(), m_camera);
}

void SpineLabScreen::renderVertebra(const Spinewise::Vertebra& v, bool useBase,const glm::mat4& view, const glm::mat4& proj,float alpha){
    glm::mat4 model(1.0f);
    const glm::vec3& pos = useBase ? v.basePosition : v.currentPosition;
    model = glm::translate(model, pos);
    if (!useBase)
    {
        model = glm::rotate(model, v.rotationEuler.z, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::rotate(model, v.rotationEuler.x, glm::vec3(1.0f, 0.0f, 0.0f));
        model = glm::rotate(model, v.rotationEuler.y, glm::vec3(0.0f, 1.0f, 0.0f));
    }
    model = glm::scale(model, v.scale);

    m_shader->setMat4("uModel",      model);
    m_shader->setMat4("uView",       view);
    m_shader->setMat4("uProjection", proj);
    m_shader->setFloat("uAlpha",     alpha);

    const auto& vInfo = (!useBase && v.id >= 0 && v.id < static_cast<int>(m_highlightState.vertebraHighlights.size()))
                        ? m_highlightState.vertebraHighlights[v.id]
                        : Spinewise::VertebraHighlightInfo{};

    glm::vec3 color = render::kBoneBaseColor;
    if (v.id <= 4)
        color = Spinewise::kLumbarAnatomicalColor;
    else if (v.id <= 16)
        color = render::kBoneBaseColor;
    else
        color = Spinewise::kCervicalAnatomicalColor;

    if (!useBase && vInfo.type != Spinewise::VertebraHighlightType::None)
        color = vInfo.color;

    glVertexAttrib3f(1, color.r, color.g, color.b);

    const bool enableSide = m_highlightParams.enableSideVisualization && vInfo.isAffected;
    m_shader->setInt("uEnableSideViz", enableSide ? 1 : 0);

    const float convexDir = (m_highlightState.primaryConvexDirection == Spinewise::Direction::Right) ? -1.0f : 1.0f;
    m_shader->setFloat("uConvexDir", convexDir);
    m_shader->setVec3("uConvexColor", m_highlightParams.convexColor);
    m_shader->setVec3("uConcaveColor", m_highlightParams.concaveColor);

    glBindVertexArray(m_vertebraVAO);
    glDrawArrays(GL_TRIANGLES, 0, m_vertebraVertexCount);
    glBindVertexArray(m_cubeVAO); // Kembalikan ke cubeVAO agar renderSideIndicators tetap aman
}

void SpineLabScreen::renderSideIndicators(const glm::mat4& view, const glm::mat4& proj)
{
    if (!m_highlightParams.enableSideVisualization) return;

    render::applyBlinnPhongMaterial(*m_shader, render::kIndicatorMaterial);

    const float convexX = (m_highlightState.primaryConvexDirection == Spinewise::Direction::Right) ? -2.8f : 2.8f;
    const float concaveX = -convexX;

    m_shader->setInt("uEnableSideViz", 0);

    // Convex Side Guide Indicator
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(convexX, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(0.25f, 6.0f, 0.25f));
        m_shader->setMat4("uModel", model);
        m_shader->setMat4("uView", view);
        m_shader->setMat4("uProjection", proj);
        m_shader->setFloat("uAlpha", 0.75f);
        glVertexAttrib3f(1, m_highlightParams.convexColor.r, m_highlightParams.convexColor.g, m_highlightParams.convexColor.b);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    // Concave Side Guide Indicator
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(concaveX, 0.0f, 0.0f));
        model = glm::scale(model, glm::vec3(0.25f, 6.0f, 0.25f));
        m_shader->setMat4("uModel", model);
        m_shader->setMat4("uView", view);
        m_shader->setMat4("uProjection", proj);
        m_shader->setFloat("uAlpha", 0.75f);
        glVertexAttrib3f(1, m_highlightParams.concaveColor.r, m_highlightParams.concaveColor.g, m_highlightParams.concaveColor.b);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
}

void SpineLabScreen::renderReference(const glm::mat4& view, const glm::mat4& proj, float alpha)
{
    for (const auto& v : m_app.spine().vertebrae())
        renderVertebra(v, /*useBase=*/true, view, proj, alpha);
}

void SpineLabScreen::renderDeformed(const glm::mat4& view, const glm::mat4& proj, float alpha)
{
    for (const auto& v : m_app.spine().vertebrae())
        renderVertebra(v, /*useBase=*/false, view, proj, alpha);
}

void SpineLabScreen::renderSingle(int fbW, int fbH)
{
    glViewport(0, 0, fbW, fbH);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    const glm::mat4 view = m_camera.viewMatrix();
    const glm::mat4 proj = m_camera.projectionMatrix();

    glBindVertexArray(m_cubeVAO);
    renderDeformed(view, proj, 1.0f);
    renderSideIndicators(view, proj);
    glBindVertexArray(0);
}

void SpineLabScreen::renderSideBySide(int fbW, int fbH)
{
    const int halfW = fbW / 2;

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

    const glm::mat4 view = m_camera.viewMatrix();
    const glm::mat4 proj = m_camera.projectionMatrix();

    glBindVertexArray(m_cubeVAO);

    glViewport(0, 0, halfW, fbH);
    glScissor(0, 0, halfW, fbH);
    glEnable(GL_SCISSOR_TEST);
    glClear(GL_DEPTH_BUFFER_BIT); 
    renderReference(view, proj, 1.0f);

    glViewport(halfW, 0, fbW - halfW, fbH);
    glScissor(halfW, 0, fbW - halfW, fbH);
    glClear(GL_DEPTH_BUFFER_BIT);
    renderDeformed(view, proj, 1.0f);
    renderSideIndicators(view, proj);

    glDisable(GL_SCISSOR_TEST);
    glBindVertexArray(0);

    glViewport(0, 0, fbW, fbH);
}

void SpineLabScreen::renderOverlay(int fbW, int fbH)
{
    glViewport(0, 0, fbW, fbH);

    const glm::mat4 view = m_camera.viewMatrix();
    const glm::mat4 proj = m_camera.projectionMatrix();

    glBindVertexArray(m_cubeVAO);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    renderReference(view, proj, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE); 
    renderDeformed(view, proj, m_overlayAlpha);
    renderSideIndicators(view, proj);

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    glBindVertexArray(0);
}

void SpineLabScreen::render()
{
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.10f, 0.10f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (!m_shader || m_cubeVAO == 0)
        return;

    m_shader->use();
    render::applyBlinnPhongLighting(*m_shader, m_camera.position(), render::kBoneMaterial);

    const int fbW = m_app.framebufferWidth();
    const int fbH = m_app.framebufferHeight();

    switch (m_comparisonMode)
    {
    case ComparisonMode::SideBySide:
        renderSideBySide(fbW, fbH);
        break;
    case ComparisonMode::Overlay:
        renderOverlay(fbW, fbH);
        break;
    case ComparisonMode::None:
    default:
        renderSingle(fbW, fbH);
        break;
    }
}

void SpineLabScreen::drawUI()
{
    ui::drawTopBar(m_app, name());

    // Panel mengedit salinan; kalau ada perubahan, kirim ke SpineController
    Spinewise::SpineParams edited = m_app.spine().params();
    if (ui::drawSpineParamsPanel(edited, m_highlightParams, m_highlightState))
    {
        m_app.spine().apply(edited);
    }

    ImGui::Begin("Camera Controls");

    if (ImGui::Button("Front View (Coronal)"))
        m_camera.requestPreset(CameraPreset::Front);
    ImGui::SameLine();
    if (ImGui::Button("Side View (Sagital)"))
        m_camera.requestPreset(CameraPreset::Side);
    ImGui::SameLine();
    if (ImGui::Button("3D View / Angled View"))
    {
        m_camera.reset();
        m_camera.orbitBy(1.1f, 0.35f);
        m_camera.zoom(-15.0f);
    }

    ImGui::Separator();
    if (ImGui::Button("Putar Animasi Transisi (1.5s)"))
        m_app.spine().replayTransition();
    ImGui::SameLine();
    if (ImGui::Button("Reset ke Normal"))
        m_app.spine().reset();

    ImGui::Separator();
    ImGui::Text("Mode Perbandingan:");
    ImGui::Spacing();

    const bool isNone       = (m_comparisonMode == ComparisonMode::None);
    const bool isSideBySide = (m_comparisonMode == ComparisonMode::SideBySide);
    const bool isOverlay    = (m_comparisonMode == ComparisonMode::Overlay);

    if (isNone)
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    if (ImGui::Button("Normal"))
        m_comparisonMode = ComparisonMode::None;
    if (isNone)
        ImGui::PopStyleColor();

    ImGui::SameLine();

    if (isSideBySide)
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    if (ImGui::Button("Berdampingan"))
        m_comparisonMode = ComparisonMode::SideBySide;
    if (isSideBySide)
        ImGui::PopStyleColor();

    ImGui::SameLine();

    if (isOverlay)
        ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    if (ImGui::Button("Overlay"))
        m_comparisonMode = ComparisonMode::Overlay;
    if (isOverlay)
        ImGui::PopStyleColor();

    if (m_comparisonMode == ComparisonMode::Overlay)
    {
        ImGui::Spacing();
        ImGui::SliderFloat("Transparansi Overlay", &m_overlayAlpha, 0.1f, 0.9f, "%.2f");
    }

    if (m_comparisonMode == ComparisonMode::SideBySide)
    {
        ImGui::Spacing();
        ImGui::TextDisabled("Kiri: Normal   |   Kanan: Deformasi");
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    ui::drawExplanationAndReferences(m_app.education(), &m_app.spine().params());

    ImGui::End();
}

