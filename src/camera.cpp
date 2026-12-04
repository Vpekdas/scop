#include "camera.hpp"

void Camera::Move(const Vector3& movement, float turn)
{
    pos.x += movement.x;
    pos.y += movement.y;
    pos.z += movement.z;
    rotationAngle += turn;
}
