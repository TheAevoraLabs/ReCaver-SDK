// CameraEdgeDemo.h - Self-contained real-time viewport boundary & projection test.
// Demonstrates analytical camera frustum bounds, screen-to-world unprojection,
// and offscreen indicator edge clamping with zero stepping loops.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_TEST_CAMERA_EDGE_DEMO_H
#define CAVER_TEST_CAMERA_EDGE_DEMO_H

#include "../core/Vector2.h"
#include "../core/Vector3.h"
#include "../core/Rectangle.h"
#include "../core/Matrix4.h"
#include "../core/Geometry2D.h"
#include "../scene/Scene.h"
#include "../scene/SceneObject.h"
#include "../core/Camera.h"
#include "../render/RenderingContext.h"

#ifdef CAVER_DESKTOP_EXPERIMENTAL
#include "../render/GL3Loader.h"
#endif

#if (defined(CAVER_DESKTOP) || (defined(__linux__) && !defined(ANDROID) && !defined(__ANDROID__)))
#include <SDL2/SDL.h>
#define CAVER_EDGE_DEMO_HAS_SDL 1
#endif

#include <GLES/gl.h>
#include <cmath>
#include <vector>
#include <chrono>

namespace Caver {

class CameraEdgeDemo {
public:
    struct EdgeVertex {
        float x, y, z;
        float r, g, b, a;
        float u, v;
    };

    static void Render(Scene* scene, RenderingContext* context,
                       const Matrix4& cameraMatrix, const Matrix4& projectionMatrix) {
        if (!scene || !context) return;

        static bool s_edgeDemoEnabled = false;

#if defined(CAVER_EDGE_DEMO_HAS_SDL)
        const Uint8* keyState = SDL_GetKeyboardState(nullptr);
        static bool s_lastF9 = false;
        bool curF9 = keyState ? (keyState[SDL_SCANCODE_F9] != 0) : false;
        if (curF9 && !s_lastF9) {
            s_edgeDemoEnabled = !s_edgeDemoEnabled;
        }
        s_lastF9 = curF9;
#endif

        if (!s_edgeDemoEnabled) return;

        Camera* camera = scene->m_camera.get();
        if (!camera) return;

        static auto s_startTime = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        float t = std::chrono::duration<float>(now - s_startTime).count();

        // 1. Analytical Viewport Bounds on Gameplay Plane (Z = 0)
        Rectangle bounds = camera->AABBOnZPlane(0.0f);
        if (bounds.width < 1.0f || bounds.height < 1.0f) return;

        std::vector<EdgeVertex> vertices;
        vertices.reserve(1024);

        // Viewport border colors
        const float colCyan[4]   = {0.10f, 0.85f, 1.00f, 0.85f};
        const float colGold[4]   = {1.00f, 0.80f, 0.15f, 0.95f};
        const float colMagenta[4]= {1.00f, 0.25f, 0.70f, 0.90f};
        const float colEmerald[4]= {0.20f, 1.00f, 0.50f, 0.95f};

        float pMinX = bounds.x;
        float pMaxX = bounds.x + bounds.width;
        float pMinY = bounds.y;
        float pMaxY = bounds.y + bounds.height;
        float lineWidth = 2.4f;

        // Draw 4 boundary edges of the analytical frustum
        AddLineQuad(vertices, Vector2(pMinX, pMinY), Vector2(pMaxX, pMinY), lineWidth, colCyan, 0.0f, bounds.width);
        AddLineQuad(vertices, Vector2(pMaxX, pMinY), Vector2(pMaxX, pMaxY), lineWidth, colCyan, 0.0f, bounds.height);
        AddLineQuad(vertices, Vector2(pMaxX, pMaxY), Vector2(pMinX, pMaxY), lineWidth, colCyan, 0.0f, bounds.width);
        AddLineQuad(vertices, Vector2(pMinX, pMaxY), Vector2(pMinX, pMinY), lineWidth, colCyan, 0.0f, bounds.height);

        // Corner reticle brackets
        float cLen = 22.0f;
        // Bottom-left
        AddLineQuad(vertices, Vector2(pMinX, pMinY), Vector2(pMinX + cLen, pMinY), 3.8f, colGold, 0.0f, cLen);
        AddLineQuad(vertices, Vector2(pMinX, pMinY), Vector2(pMinX, pMinY + cLen), 3.8f, colGold, 0.0f, cLen);
        // Bottom-right
        AddLineQuad(vertices, Vector2(pMaxX, pMinY), Vector2(pMaxX - cLen, pMinY), 3.8f, colGold, 0.0f, cLen);
        AddLineQuad(vertices, Vector2(pMaxX, pMinY), Vector2(pMaxX, pMinY + cLen), 3.8f, colGold, 0.0f, cLen);
        // Top-left
        AddLineQuad(vertices, Vector2(pMinX, pMaxY), Vector2(pMinX + cLen, pMaxY), 3.8f, colGold, 0.0f, cLen);
        AddLineQuad(vertices, Vector2(pMinX, pMaxY), Vector2(pMinX, pMaxY - cLen), 3.8f, colGold, 0.0f, cLen);
        // Top-right
        AddLineQuad(vertices, Vector2(pMaxX, pMaxY), Vector2(pMaxX - cLen, pMaxY), 3.8f, colGold, 0.0f, cLen);
        AddLineQuad(vertices, Vector2(pMaxX, pMaxY), Vector2(pMaxX, pMaxY - cLen), 3.8f, colGold, 0.0f, cLen);

        // 2. Offscreen Indicator Clamping Demo
        Vector2 camCenter(bounds.x + bounds.width * 0.5f, bounds.y + bounds.height * 0.5f);
        int objCount = 0;

        for (auto it = scene->m_objectsByIdentifier.begin();
             it != scene->m_objectsByIdentifier.end() && objCount < 16; ++it) {
            SceneObject* obj = it->second.get();
            if (!obj || obj->m_hidden) continue;

            const std::string& id = obj->m_identifier;
            if (id == "hero" || id.find("camera") != std::string::npos) continue;

            Vector2 targetPos(obj->m_position.x, obj->m_position.y);
            float distSq = (targetPos.x - camCenter.x) * (targetPos.x - camCenter.x) +
                           (targetPos.y - camCenter.y) * (targetPos.y - camCenter.y);

            // Filter to targets within 950 units of the screen
            if (distSq > 950.0f * 950.0f || distSq < 10.0f) continue;

            bool isInside = bounds.PointInside(targetPos);
            if (isInside) {
                // In-viewport target reticle
                AddDiamondReticle(vertices, targetPos, 9.0f, colEmerald);
            } else {
                // Offscreen target chevron clamped directly to viewport perimeter
                Vector2 indicatorPos;
                float angleDeg = 0.0f;
                bool isOffscreen = false;
                bool ok = Geometry2D::GetOffscreenIndicator(targetPos, camCenter, bounds, 20.0f,
                                                            &indicatorPos, &angleDeg, &isOffscreen);
                if (ok && isOffscreen) {
                    float angleRad = angleDeg * 0.0174532925f;
                    AddChevron(vertices, indicatorPos, angleRad, 14.0f, colMagenta);
                }
            }
            ++objCount;
        }

        // 3. Mouse Screen-to-World Interactive Unprojection Cursor
#if defined(CAVER_EDGE_DEMO_HAS_SDL)
        int mouseX = 0, mouseY = 0;
        SDL_GetMouseState(&mouseX, &mouseY);
        int winW = 1280, winH = 720;
        SDL_Window* activeWin = SDL_GL_GetCurrentWindow();
        if (activeWin) {
            SDL_GetWindowSize(activeWin, &winW, &winH);
        }

        if (winW > 0 && winH > 0) {
            Vector2 screenPt(static_cast<float>(mouseX), static_cast<float>(winH - mouseY));
            Vector3 worldPos = camera->WorldPositionFromScreenPoint(screenPt,
                Rectangle(0.0f, 0.0f, static_cast<float>(winW), static_cast<float>(winH)), 0.0f);

            // Animated crosshair and ripple beacon at the cursor world unprojection point
            Vector2 cursorWorld(worldPos.x, worldPos.y);
            float pulse = 7.0f + 2.5f * std::sin(t * 8.0f);
            AddDiamondReticle(vertices, cursorWorld, pulse, colGold);
            AddLineQuad(vertices, Vector2(cursorWorld.x - 18.0f, cursorWorld.y),
                                  Vector2(cursorWorld.x + 18.0f, cursorWorld.y), 2.0f, colGold, 0.0f, 36.0f);
            AddLineQuad(vertices, Vector2(cursorWorld.x, cursorWorld.y - 18.0f),
                                  Vector2(cursorWorld.x, cursorWorld.y + 18.0f), 2.0f, colGold, 0.0f, 36.0f);
        }
#endif

        if (vertices.empty()) return;

        RenderMesh(context, cameraMatrix, projectionMatrix, vertices.data(), vertices.size(), t);
    }

private:
    static void AddLineQuad(std::vector<EdgeVertex>& out,
                            const Vector2& p0, const Vector2& p1,
                            float thickness, const float col[4],
                            float u0, float u1) {
        float dx = p1.x - p0.x;
        float dy = p1.y - p0.y;
        float len = std::sqrt(dx * dx + dy * dy);
        if (len < 0.001f) return;

        float nx = (-dy / len) * (thickness * 0.5f);
        float ny = ( dx / len) * (thickness * 0.5f);

        EdgeVertex v0 = {p0.x - nx, p0.y - ny, 8.0f, col[0], col[1], col[2], col[3], u0, -1.0f};
        EdgeVertex v1 = {p0.x + nx, p0.y + ny, 8.0f, col[0], col[1], col[2], col[3], u0,  1.0f};
        EdgeVertex v2 = {p1.x - nx, p1.y - ny, 8.0f, col[0], col[1], col[2], col[3], u1, -1.0f};
        EdgeVertex v3 = {p1.x + nx, p1.y + ny, 8.0f, col[0], col[1], col[2], col[3], u1,  1.0f};

        out.push_back(v0);
        out.push_back(v1);
        out.push_back(v2);

        out.push_back(v1);
        out.push_back(v3);
        out.push_back(v2);
    }

    static void AddDiamondReticle(std::vector<EdgeVertex>& out,
                                  const Vector2& pos, float r,
                                  const float col[4]) {
        Vector2 top   (pos.x, pos.y + r);
        Vector2 right (pos.x + r, pos.y);
        Vector2 bottom(pos.x, pos.y - r);
        Vector2 left  (pos.x - r, pos.y);

        AddLineQuad(out, top, right, 2.0f, col, 0.0f, r);
        AddLineQuad(out, right, bottom, 2.0f, col, 0.0f, r);
        AddLineQuad(out, bottom, left, 2.0f, col, 0.0f, r);
        AddLineQuad(out, left, top, 2.0f, col, 0.0f, r);
    }

    static void AddChevron(std::vector<EdgeVertex>& out,
                           const Vector2& pos, float angle, float size,
                           const float col[4]) {
        float cosA = std::cos(angle);
        float sinA = std::sin(angle);

        // Forward tip
        Vector2 tip(pos.x + cosA * size, pos.y + sinA * size);

        // Wing 1
        float a1 = angle + 2.45f;
        Vector2 wing1(tip.x + std::cos(a1) * size, tip.y + std::sin(a1) * size);

        // Wing 2
        float a2 = angle - 2.45f;
        Vector2 wing2(tip.x + std::cos(a2) * size, tip.y + std::sin(a2) * size);

        AddLineQuad(out, wing1, tip, 3.2f, col, 0.0f, size);
        AddLineQuad(out, tip, wing2, 3.2f, col, 0.0f, size);
    }

    static void RenderMesh(RenderingContext* context,
                           const Matrix4& cameraMatrix,
                           const Matrix4& projectionMatrix,
                           const EdgeVertex* vertices,
                           size_t count,
                           float timeVal) {
#ifdef CAVER_DESKTOP_EXPERIMENTAL
        if (*(const int*)context == (int)RenderingAPIGL3) {
            static unsigned int s_prog = 0;
            static unsigned int s_vbo = 0;
            static unsigned int s_vao = 0;
            static int s_locMVP = -1;
            static int s_locTime = -1;

            if (s_prog == 0) {
                const char* vSrc =
                    "#version 330 core\n"
                    "layout(location = 0) in vec3 aPos;\n"
                    "layout(location = 1) in vec4 aCol;\n"
                    "layout(location = 2) in vec2 aUV;\n"
                    "uniform mat4 uMVP;\n"
                    "out vec4 vCol;\n"
                    "out vec2 vUV;\n"
                    "void main() {\n"
                    "    vCol = aCol;\n"
                    "    vUV = aUV;\n"
                    "    gl_Position = uMVP * vec4(aPos, 1.0);\n"
                    "}\n";

                const char* fSrc =
                    "#version 330 core\n"
                    "in vec4 vCol;\n"
                    "in vec2 vUV;\n"
                    "uniform float uTime;\n"
                    "out vec4 FragColor;\n"
                    "void main() {\n"
                    "    float d = abs(vUV.y);\n"
                    "    float core = exp(-d * d * 16.0);\n"
                    "    float glow = exp(-d * 2.8);\n"
                    "    float scan = 0.90 + 0.10 * sin(vUV.x * 0.10 - uTime * 6.0);\n"
                    "    vec3 coreColor = vec3(2.2, 2.2, 2.2);\n"
                    "    vec3 col = mix(vCol.rgb * 1.5, coreColor, core * 0.75) * scan;\n"
                    "    float alpha = (core * 0.95 + glow * 0.60) * vCol.a;\n"
                    "    FragColor = vec4(col * alpha, alpha);\n"
                    "}\n";

                unsigned int vs = g_gl3.CreateShader(0x8B31 /* GL_VERTEX_SHADER */);
                g_gl3.ShaderSource(vs, 1, &vSrc, nullptr);
                g_gl3.CompileShader(vs);

                unsigned int fs = g_gl3.CreateShader(0x8B30 /* GL_FRAGMENT_SHADER */);
                g_gl3.ShaderSource(fs, 1, &fSrc, nullptr);
                g_gl3.CompileShader(fs);

                s_prog = g_gl3.CreateProgram();
                g_gl3.AttachShader(s_prog, vs);
                g_gl3.AttachShader(s_prog, fs);
                g_gl3.LinkProgram(s_prog);

                g_gl3.DeleteShader(vs);
                g_gl3.DeleteShader(fs);

                s_locMVP = g_gl3.GetUniformLocation(s_prog, "uMVP");
                s_locTime = g_gl3.GetUniformLocation(s_prog, "uTime");

                g_gl3.GenVertexArrays(1, &s_vao);
                g_gl3.GenBuffers(1, &s_vbo);

                g_gl3.BindVertexArray(s_vao);
                g_gl3.BindBuffer(0x8892 /* GL_ARRAY_BUFFER */, s_vbo);

                // layout 0: pos (3 floats)
                g_gl3.EnableVertexAttribArray(0);
                g_gl3.VertexAttribPointer(0, 3, 0x1406 /* GL_FLOAT */, 0, sizeof(EdgeVertex), (void*)0);

                // layout 1: col (4 floats)
                g_gl3.EnableVertexAttribArray(1);
                g_gl3.VertexAttribPointer(1, 4, 0x1406 /* GL_FLOAT */, 0, sizeof(EdgeVertex), (void*)(3 * sizeof(float)));

                // layout 2: uv (2 floats)
                g_gl3.EnableVertexAttribArray(2);
                g_gl3.VertexAttribPointer(2, 2, 0x1406 /* GL_FLOAT */, 0, sizeof(EdgeVertex), (void*)(7 * sizeof(float)));

                g_gl3.BindVertexArray(0);
            }

            Matrix4 mvp;
            C_Matrix4Mul((const float*)&projectionMatrix, (const float*)&cameraMatrix, (float*)&mvp);

            g_gl3.BindBuffer(0x8892 /* GL_ARRAY_BUFFER */, s_vbo);
            g_gl3.BufferData(0x8892 /* GL_ARRAY_BUFFER */, count * sizeof(EdgeVertex), vertices, 0x88E8 /* GL_DYNAMIC_DRAW */);

            glEnable(GL_BLEND);
            glBlendFunc(GL_ONE, GL_ONE);
            glDisable(GL_CULL_FACE);
            glDepthMask(GL_FALSE);

            g_gl3.UseProgram(s_prog);
            if (s_locMVP >= 0) g_gl3.UniformMatrix4fv(s_locMVP, 1, 0, (const float*)&mvp);
            if (s_locTime >= 0) g_gl3.Uniform1f(s_locTime, timeVal);

            g_gl3.BindVertexArray(s_vao);
            glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(count));
            g_gl3.BindVertexArray(0);

            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_TRUE);
            glEnable(GL_CULL_FACE);
            return;
        }
#endif

        // Compatibility fallback
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE);
        glDepthMask(GL_FALSE);
        glDisable(GL_CULL_FACE);

        context->SetProjectionMatrix(projectionMatrix);
        context->SetMatrix(cameraMatrix);
        context->SetLightingEnabled(false);
        context->UseProgram(0);

        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);

        glVertexPointer(3, GL_FLOAT, sizeof(EdgeVertex), &vertices[0].x);
        glColorPointer(4, GL_FLOAT, sizeof(EdgeVertex), &vertices[0].r);

        glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(count));

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_TRUE);
        glEnable(GL_CULL_FACE);
    }
};

} // namespace Caver

#endif // CAVER_TEST_CAMERA_EDGE_DEMO_H
