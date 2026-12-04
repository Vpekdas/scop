#pragma once

#include "math/Matrix4.hpp"

struct Transform
{
    Vector3 position;
    Matrix4 rotation;

    Matrix4 GetModelMatrix(const Vector3& pivot) const
    {
        // Matrix4 multiplies the rows of its column-major storage.
        return Matrix4::translation(-pivot) * rotation * Matrix4::translation(position);
    }
};
