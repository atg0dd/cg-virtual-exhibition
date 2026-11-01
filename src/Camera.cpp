#include "Camera.h"

#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

static const glm::vec3 WORLD_UP(0.0f, 1.0f, 0.0f);

Camera::Camera(glm::vec3 startPosition, float startYaw, float startPitch)
    : position(startPosition), yaw(startYaw), pitch(startPitch)
{
    updateVectors();
}

glm::mat4 Camera::viewMatrix() const
{
    return glm::lookAt(position, position + m_front, m_up);
}

glm::mat4 Camera::projectionMatrix(float aspect) const
{
    return glm::perspective(glm::radians(fov), aspect, 0.05f, 100.0f);
}

void Camera::move(CameraMove direction, float deltaTime, bool fast)
{
    const float distance = speed * deltaTime * (fast ? 2.5f : 1.0f);

    // Walk on the floor: ignore the vertical part of where we look,
    // so looking down and pressing W doesn't walk into the ground.
    // (pitch is clamped below 90 degrees, so x/z are never both zero)
    const glm::vec3 flatFront = glm::normalize(glm::vec3(m_front.x, 0.0f, m_front.z));

    switch (direction)
    {
        case CameraMove::Forward:  position += flatFront * distance; break;
        case CameraMove::Backward: position -= flatFront * distance; break;
        case CameraMove::Left:     position -= m_right * distance;   break;
        case CameraMove::Right:    position += m_right * distance;   break;
        case CameraMove::Up:       position += WORLD_UP * distance;  break;
        case CameraMove::Down:     position -= WORLD_UP * distance;  break;
    }
}

void Camera::rotate(float mouseDx, float mouseDy)
{
    // screen y grows downward, pitch grows upward
    turn(mouseDx * sensitivity, -mouseDy * sensitivity);
}

void Camera::turn(float yawDegrees, float pitchDegrees)
{
    yaw = std::fmod(yaw + yawDegrees, 360.0f);
    pitch = glm::clamp(pitch + pitchDegrees, -89.0f, 89.0f);
    updateVectors();
}

// Spherical -> Cartesian: turn the two angles into a unit direction vector
void Camera::updateVectors()
{
    const float y = glm::radians(yaw);
    const float p = glm::radians(pitch);

    m_front = glm::normalize(glm::vec3(std::cos(y) * std::cos(p),
                                       std::sin(p),
                                       std::sin(y) * std::cos(p)));
    m_right = glm::normalize(glm::cross(m_front, WORLD_UP));
    m_up    = glm::normalize(glm::cross(m_right, m_front));
}
