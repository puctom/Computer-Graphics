#include "intersect.h"
// Suppress warnings in third-party code.
#include <framework/disable_all_warnings.h>
DISABLE_WARNINGS_PUSH()
#include <glm/geometric.hpp>
#include <glm/gtx/component_wise.hpp>
#include <glm/vector_relational.hpp>
DISABLE_WARNINGS_POP()
#include <cmath>
#include <limits>


bool pointInTriangle(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, const glm::vec3& n, const glm::vec3& p) {
    // TODO: implement this function.
    // The triangle's vectors
    glm::vec3 vectorA = v1 - v0;
    glm::vec3 vectorB = v2 - v1;
    glm::vec3 vectorC = v0 - v2;

    // The vectors to the point P
    glm::vec3 V0p = p - v0;
    glm::vec3 V1p = p - v1;
    glm::vec3 V2p = p - v2;

    // Normal vectors
    glm::vec3 normalA = glm::cross(vectorA, V0p);
    glm::vec3 normalB = glm::cross(vectorB, V1p);
    glm::vec3 normalC = glm::cross(vectorC, V2p);

    return glm::dot(normalA, normalB) >= 0 && glm::dot(normalA, normalC) >= 0 && glm::dot(normalB, normalC);
}

bool intersectRayWithPlane(const Plane& plane, Ray& ray)
{
    // TODO: implement this function.
    float newTforRay = (plane.D - glm::dot(ray.origin, plane.normal)) / (glm::dot(ray.direction, plane.normal));

    if (newTforRay > 0 && newTforRay < ray.t) {
        ray.t = newTforRay;
    }

    return newTforRay > 0;
}

Plane trianglePlane(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2)
{
    // TODO: implement this function.
    Plane plane;
    plane.normal = glm::cross((v0 - v2), (v1 - v2)) / glm::length(glm::cross((v0 - v2), (v1 - v2)));
    plane.D = glm::dot(plane.normal, v0);

    return plane;
}

/// Input: the three vertices of the triangle
/// Output: if intersects then modify the hit parameter ray.t and return true, otherwise return false
bool intersectRayWithTriangle(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, Ray& ray, HitInfo& hitInfo)
{
    // TODO: implement this function.

    // bRUH Whats up with that hitinfo, boys

    Plane currentTrianglePlane = trianglePlane(v0, v1, v2);
    float tempT = ray.t;
    bool intersectPlane = intersectRayWithPlane(currentTrianglePlane, ray);
    bool intersectTriangle = pointInTriangle(v0, v1, v2, currentTrianglePlane.normal, ray.origin + ray.t * ray.direction);

    if (intersectPlane)
        if (!intersectTriangle)
            ray.t = tempT;


    return intersectTriangle;
}

/// Input: a sphere with the following attributes: sphere.radius, sphere.center
/// Output: if intersects then modify the hit parameter ray.t and return true, otherwise return false
bool intersectRayWithShape(const Sphere& sphere, Ray& ray, HitInfo& hitInfo)
{
    // TODO: implement this function.
    
    // bRUH Whats up with that hitinfo, boys
    float dX = ray.direction.x;
    float dY = ray.direction.y;
    float dZ = ray.direction.z;

    float oX = ray.origin.x - sphere.center.x;
    float oY = ray.origin.y - sphere.center.y;
    float oZ = ray.origin.z - sphere.center.z;

    float alpha = std::pow(dX, 2) + std::pow(dY, 2) + std::pow(dZ, 2);
    float beta = 2 * (dX * oX + dY * oY + dZ * oZ);
    float gamma = std::pow(oX, 2) + std::pow(oY, 2) + std::pow(oZ, 2) - std::pow(sphere.radius, 2);

    float discriminant = beta * beta - 4 * alpha * gamma;
    float abc = -beta / 2 * alpha;

    if (discriminant < 0)
        return false;
    else if (discriminant == 0) {
        if (abc > 0)
            ray.t = abc;
        return abc > 0;
    } else {
        float t0 = abc + std::sqrt(discriminant) / 2 * alpha;
        float t1 = abc - std ::sqrt(discriminant) / 2 * alpha;

        float t = std::min(t0, t1);

        if (t > 0) {
            if (ray.t > t)
                ray.t = t;
        }

        return t > 0;
    }
}

/// Input: an axis-aligned bounding box with the following parameters: minimum coordinates box.lower and maximum coordinates box.upper
/// Output: if intersects then modify the hit parameter ray.t and return true, otherwise return false
bool intersectRayWithShape(const AxisAlignedBox& box, Ray& ray)
{
    // TODO: implement this function.
    glm::vec3 tUpper = (box.lower - ray.origin) / ray.direction;
    glm::vec3 tLower = (box.upper - ray.origin) / ray.direction;

    glm::vec3 txMin = glm::min(tLower, tUpper);
    glm::vec3 txMax = glm::max(tLower, tUpper);

    float tInX = glm::min(txMin.x, txMax.x);
    float tInY = glm::min(txMin.y, txMax.y);
    float tInZ = glm::min(txMin.z, txMax.z);

    float tOutX = glm::max(txMin.x, txMax.x);
    float tOutY = glm::max(txMin.y, txMax.y);
    float tOutZ = glm::max(txMin.z, txMax.z);

    float tIn = glm::max(glm::max(tInX, tInY), tInZ);
    float tOut = glm::min(glm::min(tOutX, tOutY), tOutZ);

    if (tIn > tOut || tOut < 0)
        return false;
    else {
        float t = std::min(tIn, tOut);
        if (ray.t > t)
            ray.t = t;
    }
}
