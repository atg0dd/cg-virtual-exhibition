#pragma once

#include <glm/glm.hpp>

enum class CameraMove { Forward, Backward, Left, Right, Up, Down };

// First-person camera. Yaw/pitch angles (degrees) decide where it looks;
// WASD walks on the floor plane, Q/E moves down/up.
class Camera
{
public:
    explicit Camera(glm::vec3 startPosition = glm::vec3(0.0f, 1.7f, 4.5f),
                    float startYaw = -90.0f, float startPitch = 0.0f);

    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspect) const;

    void move(CameraMove direction, float deltaTime, bool fast);
    void rotate(float mouseDx, float mouseDy);   // mouse movement in pixels
    void turn(float yawDegrees, float pitchDegrees);  // direct angles (arrow keys)

    // Public so the GUI can show and edit them directly
    glm::vec3 position;
    float yaw;                  // -90 = looking down -Z
    float pitch;                // clamped to (-89, 89) so the view never flips
    float fov = 60.0f;          // vertical field of view, degrees
    float speed = 3.0f;         // meters per second
    float sensitivity = 0.1f;   // degrees per pixel of mouse movement
    float turnSpeed = 90.0f;    // degrees per second for the arrow keys

    glm::vec3 front() const { return m_front; }

private:
    void updateVectors();

    glm::vec3 m_front{0.0f, 0.0f, -1.0f};
    glm::vec3 m_right{1.0f, 0.0f, 0.0f};
    glm::vec3 m_up{0.0f, 1.0f, 0.0f};
};
