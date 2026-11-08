// RaycastDemo.h - Self-contained multi-bounce raycast laser tracer demo.
// Demonstrates high-performance scene collision raycasting with real-time shader rendering.
// Credit: Quantum Creeper / Aevora Labs.

#ifndef CAVER_TEST_RAYCAST_DEMO_H
#define CAVER_TEST_RAYCAST_DEMO_H

#include "../core/Vector2.h"
#include "../core/Vector3.h"
#include "../core/Rectangle.h"
#include "../core/Matrix4.h"
#include "../scene/Scene.h"
#include "../scene/SceneObject.h"
#include "../core/Camera.h"
#include "../physics/Raycast.h"
#include "../render/RenderingContext.h"

#ifdef CAVER_DESKTOP_EXPERIMENTAL
#include "../render/GL3Loader.h"
#endif

#if (defined(CAVER_DESKTOP) || (defined(__linux__) && !defined(ANDROID) && !defined(__ANDROID__)))
#include <SDL2/SDL.h>
#define CAVER_HAS_SDL 1
#endif

#include <GLES/gl.h>
#include <cmath>
#include <vector>
#include <chrono>

namespace Caver {

class RaycastDemo {
public:
    struct LaserVertex {
        float x, y, z;
        float r, g, b, a;
        float u, v; // u = length along beam, v = distance across beam [-1..1]
    };

    static void Render(Scene* scene, RenderingContext* context,
                       const Matrix4& cameraMatrix, const Matrix4& projectionMatrix) {
        if (!scene || !context) return;

        static bool s_demoEnabled = false;

#if defined(CAVER_HAS_SDL)
        const Uint8* keyState = SDL_GetKeyboardState(nullptr);
        static bool s_lastF8 = false;
        bool curF8 = keyState ? (keyState[SDL_SCANCODE_F8] != 0) : false;
        if (curF8 && !s_lastF8) {
            s_demoEnabled = !s_demoEnabled;
        }
        s_lastF8 = curF8;
#endif

        if (!s_demoEnabled) return;

        // Resolve Hero object and emission point
        SceneObject* hero = scene->ObjectWithIdentifier("hero").get();
        Vector2 startPos(0.0f, 0.0f);
        if (hero) {
            startPos.x = hero->m_position.x;
            startPos.y = hero->m_position.y + 12.0f; // Hero chest/staff height
        } else {
            // Fallback: use first active scene object
            for (auto it = scene->m_objectsByIdentifier.begin(); it != scene->m_objectsByIdentifier.end(); ++it) {
                if (it->second && !it->second->m_hidden) {
                    startPos.x = it->second->m_position.x;
                    startPos.y = it->second->m_position.y + 12.0f;
                    hero = it->second.get();
                    break;
                }
            }
        }

        static auto s_startTime = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        float t = std::chrono::duration<float>(now - s_startTime).count();

        // Calculate aim direction: interactive mouse/touch if held, otherwise automatic smooth sweep
        Vector2 aimDir(1.0f, 0.0f);
        bool mouseActive = false;

#if defined(CAVER_HAS_SDL)
        int mouseX = 0, mouseY = 0;
        Uint32 buttons = SDL_GetMouseState(&mouseX, &mouseY);
        int winW = 1280, winH = 720;
        SDL_Window* activeWin = SDL_GL_GetCurrentWindow();
        if (activeWin) {
            SDL_GetWindowSize(activeWin, &winW, &winH);
        }

        if ((buttons & SDL_BUTTON(SDL_BUTTON_LEFT)) && winW > 0 && winH > 0) {
            Camera* camera = scene->m_camera.get();
            if (camera) {
                // Invert mouseY for GL coordinates (Caver Y=0 is screen bottom)
                Vector2 screenPt(static_cast<float>(mouseX), static_cast<float>(winH - mouseY));
                Vector3 worldTarget = camera->WorldPositionFromScreenPoint(
                    screenPt,
                    Rectangle(0.0f, 0.0f, static_cast<float>(winW), static_cast<float>(winH)),
                    0.0f
                );
                float dx = worldTarget.x - startPos.x;
                float dy = worldTarget.y - startPos.y;
                float len = std::sqrt(dx * dx + dy * dy);
                if (len > 1.0f) {
                    aimDir.x = dx / len;
                    aimDir.y = dy / len;
                    mouseActive = true;
                }
            }
        }
#endif

        if (!mouseActive) {
            // Smooth harmonic laser sweep back and forth across terrain
            float angle = std::sin(t * 1.35f) * 1.15f + 0.35f;
            aimDir.x = std::cos(angle);
            aimDir.y = std::sin(angle);
        }

        // --- Multi-Bounce Raycast Trace ---
        std::vector<LaserVertex> vertices;
        vertices.reserve(512);

        Vector2 curPos = startPos;
        Vector2 curDir = aimDir;
        float currentLength = 0.0f;
        const int kMaxBounces = 5;

        // Bounce color palette (Cyan -> Gold -> Neon Green -> Magenta -> Violet)
        const float kColors[5][4] = {
            {0.15f, 0.90f, 1.00f, 1.0f}, // Electric Cyan
            {1.00f, 0.75f, 0.15f, 0.9f}, // Amber Gold
            {0.25f, 1.00f, 0.40f, 0.8f}, // Neon Green
            {1.00f, 0.20f, 0.85f, 0.7f}, // Hot Magenta
            {0.70f, 0.40f, 1.00f, 0.6f}  // Deep Violet
        };

        for (int b = 0; b < kMaxBounces; ++b) {
            Vector2 target(curPos.x + curDir.x * 1200.0f, curPos.y + curDir.y * 1200.0f);
            RaycastHit2D hit;
            bool hasHit = RaycastEngine::CastRay(scene, curPos, target, &hit,
                                                 RAYCAST_FILTER_ALL, hero,
                                                 -100.0f, 100.0f);

            Vector2 hitPoint = hasHit ? hit.point : target;
            float segDx = hitPoint.x - curPos.x;
            float segDy = hitPoint.y - curPos.y;
            float segDist = std::sqrt(segDx * segDx + segDy * segDy);

            const float* col = kColors[b % 5];
            float beamRadius = 3.2f * (1.0f - static_cast<float>(b) * 0.10f);

            // Emit beam quad (2 triangles) along the current segment
            AddBeamQuad(vertices, curPos, hitPoint, curDir, beamRadius, col, currentLength, currentLength + segDist);
            currentLength += segDist;

            if (hasHit) {
                // Emit glowing impact spark disc at collision point
                AddImpactSpark(vertices, hitPoint, hit.normal, col, 7.5f);

                // Reflect ray direction: R = D - 2 * (D . N) * N
                float dDotN = curDir.x * hit.normal.x + curDir.y * hit.normal.y;
                curDir.x = curDir.x - 2.0f * dDotN * hit.normal.x;
                curDir.y = curDir.y - 2.0f * dDotN * hit.normal.y;
                curDir.Normalize();

                // Advance slightly along reflected path to prevent re-intersection
                curPos = Vector2(hitPoint.x + curDir.x * 0.35f, hitPoint.y + curDir.y * 0.35f);
            } else {
                break; // Beam escaped into open sky
            }
        }

        if (vertices.empty()) return;

        // --- Render Laser Mesh ---
        RenderLaserMesh(context, cameraMatrix, projectionMatrix, vertices.data(), vertices.size(), t);
    }

private:
    static void AddBeamQuad(std::vector<LaserVertex>& out,
                            const Vector2& p0, const Vector2& p1,
                            const Vector2& dir, float radius,
                            const float col[4], float u0, float u1) {
        Vector2 normal(-dir.y * radius, dir.x * radius);

        LaserVertex v0 = {p0.x - normal.x, p0.y - normal.y, 6.0f, col[0], col[1], col[2], col[3], u0, -1.0f};
        LaserVertex v1 = {p0.x + normal.x, p0.y + normal.y, 6.0f, col[0], col[1], col[2], col[3], u0,  1.0f};
        LaserVertex v2 = {p1.x - normal.x, p1.y - normal.y, 6.0f, col[0], col[1], col[2], col[3], u1, -1.0f};
        LaserVertex v3 = {p1.x + normal.x, p1.y + normal.y, 6.0f, col[0], col[1], col[2], col[3], u1,  1.0f};

        // Triangle 1
        out.push_back(v0);
        out.push_back(v1);
        out.push_back(v2);

        // Triangle 2
        out.push_back(v1);
        out.push_back(v3);
        out.push_back(v2);
    }

    static void AddImpactSpark(std::vector<LaserVertex>& out,
                               const Vector2& center, const Vector2& normal,
                               const float col[4], float radius) {
        const int segments = 12;
        const float kPi = 3.14159265f;

        LaserVertex c = {center.x, center.y, 7.0f, 1.0f, 1.0f, 1.0f, col[3], 0.0f, 0.0f};

        for (int i = 0; i < segments; ++i) {
            float a0 = (static_cast<float>(i) / segments) * 2.0f * kPi;
            float a1 = (static_cast<float>(i + 1) / segments) * 2.0f * kPi;

            LaserVertex p0 = {center.x + std::cos(a0) * radius, center.y + std::sin(a0) * radius, 7.0f,
                              col[0], col[1], col[2], 0.0f, 1.0f, 1.0f};
            LaserVertex p1 = {center.x + std::cos(a1) * radius, center.y + std::sin(a1) * radius, 7.0f,
                              col[0], col[1], col[2], 0.0f, 1.0f, 1.0f};

            out.push_back(c);
            out.push_back(p0);
            out.push_back(p1);
        }
    }

    static void RenderLaserMesh(RenderingContext* context,
                                const Matrix4& cameraMatrix,
                                const Matrix4& projectionMatrix,
                                const LaserVertex* vertices,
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
                    "    float core = exp(-d * d * 28.0);\n"
                    "    float glow = exp(-d * 3.5);\n"
                    "    float pulse = 0.9 + 0.1 * sin(vUV.x * 0.2 - uTime * 12.0);\n"
                    "    vec3 coreColor = vec3(2.5, 2.5, 2.5);\n"
                    "    vec3 col = mix(vCol.rgb * 1.6, coreColor, core) * pulse;\n"
                    "    float alpha = (core * 1.0 + glow * 0.6) * vCol.a;\n"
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
                g_gl3.VertexAttribPointer(0, 3, 0x1406 /* GL_FLOAT */, 0, sizeof(LaserVertex), (void*)0);

                // layout 1: col (4 floats)
                g_gl3.EnableVertexAttribArray(1);
                g_gl3.VertexAttribPointer(1, 4, 0x1406 /* GL_FLOAT */, 0, sizeof(LaserVertex), (void*)(3 * sizeof(float)));

                // layout 2: uv (2 floats)
                g_gl3.EnableVertexAttribArray(2);
                g_gl3.VertexAttribPointer(2, 2, 0x1406 /* GL_FLOAT */, 0, sizeof(LaserVertex), (void*)(7 * sizeof(float)));

                g_gl3.BindVertexArray(0);
            }

            // Calculate combined MVP: Projection * CameraView
            Matrix4 mvp;
            C_Matrix4Mul((const float*)&projectionMatrix, (const float*)&cameraMatrix, (float*)&mvp);

            // Upload dynamic vertex data
            g_gl3.BindBuffer(0x8892 /* GL_ARRAY_BUFFER */, s_vbo);
            g_gl3.BufferData(0x8892 /* GL_ARRAY_BUFFER */, count * sizeof(LaserVertex), vertices, 0x88E8 /* GL_DYNAMIC_DRAW */);

            // Set states: Additive blending for brilliant luminous glow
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

            // Restore state
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_TRUE);
            glEnable(GL_CULL_FACE);
            return;
        }
#endif

        // Compatibility fallback for ES1 / Fixed-Function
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

        glVertexPointer(3, GL_FLOAT, sizeof(LaserVertex), &vertices[0].x);
        glColorPointer(4, GL_FLOAT, sizeof(LaserVertex), &vertices[0].r);

        glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(count));

        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);

        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_TRUE);
        glEnable(GL_CULL_FACE);
    }
};

} // namespace Caver

#endif // CAVER_TEST_RAYCAST_DEMO_H
