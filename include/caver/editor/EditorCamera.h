#pragma once

#include "../core/Camera.h"
#include <boost/shared_ptr.hpp>
#include <algorithm>
#include <cmath>

namespace Caver {

class EditorCamera {
public:
    const boost::shared_ptr<Camera>& View() const { return m_view; }

    void SetAngles(float yaw, float pitch) {
        const float y = yaw * 0.5f;
        const float p = pitch * 0.5f;
        m_view->m_rotation = {std::cos(y) * std::sin(p), std::sin(y) * std::cos(p),
                             -std::sin(y) * std::sin(p), std::cos(y) * std::cos(p)};
        m_view->EvaluateViewMatrix();
    }

    void SetSurface(int width, int height) {
        width = std::max(width, 1);
        height = std::max(height, 1);
        m_view->m_screenRect = {0, 0, static_cast<float>(width), static_cast<float>(height)};
        const float aspect = static_cast<float>(width) / height;
        if (m_view->m_aspect != aspect)
            m_view->SetAspectRatio(aspect);
    }

    Vector3 LocalDisplacement(float right, float up, float forward) const {
        const auto& m = m_view->m_invViewMatrix.m;
        return {m[0] * right + m[4] * up - m[8] * forward,
                m[1] * right + m[5] * up - m[9] * forward,
                m[2] * right + m[6] * up - m[10] * forward};
    }

    void Translate(float right, float up, float forward) {
        TranslateBy(LocalDisplacement(right, up, forward));
    }

    void Orbit(const Vector3& pivot, float distance) {
        const auto forward = m_view->ForwardDirection();
        m_view->m_position = {pivot.x - forward.x * distance, pivot.y - forward.y * distance,
                              pivot.z - forward.z * distance};
        m_view->EvaluateViewMatrix();
    }

    float Dolly(const Vector3& rayDirection, float focus, float steps) {
        const float next = std::max(0.006f, focus * std::exp(-0.20f *
            std::max(-16.0f, std::min(16.0f, steps))));
        const auto forward = m_view->ForwardDirection();
        const float alignment = std::max(0.1f,
            rayDirection.x * forward.x + rayDirection.y * forward.y + rayDirection.z * forward.z);
        const float travel = (focus - next) / alignment;
        TranslateBy({rayDirection.x * travel, rayDirection.y * travel, rayDirection.z * travel});
        return next;
    }

private:
    void TranslateBy(const Vector3& displacement) {
        auto& position = m_view->m_position;
        position.x += displacement.x;
        position.y += displacement.y;
        position.z += displacement.z;
        m_view->EvaluateViewMatrix();
    }

    boost::shared_ptr<Camera> m_view{new Camera()};
};

} // namespace Caver
