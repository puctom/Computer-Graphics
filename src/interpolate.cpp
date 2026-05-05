#include "interpolate.h"
#include <glm/geometric.hpp>

// TODO Standard feature
// Given three triangle vertices and a point on the triangle, compute the corresponding barycentric coordinates of the point.
// and return a vec3 with the barycentric coordinates (alpha, beta, gamma).
// - v0;     Triangle vertex 0
// - v1;     Triangle vertex 1
// - v2;     Triangle vertex 2
// - p;      Point on triangle
// - return; Corresponding barycentric coordinates for point p.
// This method is unit-tested, so do not change the function signature.
glm::vec3 computeBarycentricCoord(const glm::vec3& v0, const glm::vec3& v1, const glm::vec3& v2, const glm::vec3& p)
{
    // TODO: implement this function.
    // The triangle's vectors
    glm::vec3 vectorA = v1 - v0;
    glm::vec3 vectorB = v2 - v1;
    glm::vec3 vectorC = v0 - v2;

    // The vectors to the point P
    glm::vec3 V0p = p - v0;
    glm::vec3 V1p = p - v1;
    glm::vec3 V2p = p - v2;

    // Areas of the triangle, pV1V2 and pV2V0
    float areaTriangle = glm::length(glm::cross(vectorA, vectorC)) / 2;
    float areapV1V2 = glm::length(glm::cross(V1p, vectorB)) / 2;
    float areapV2V0 = glm::length(glm::cross(V2p, vectorC)) / 2;

    // The barycentric coordinates...
    float a = areapV1V2 / areaTriangle;
    float b = areapV2V0 / areaTriangle;
    float c = 1.0f - a - b;

    // ...inside a vector
    glm::vec3 baryNorm = glm::vec3(a, b, c);

    return baryNorm;
}

// TODO Standard feature
// Linearly interpolate three normals using barycentric coordinates.
// - n0;     Triangle normal 0
// - n1;     Triangle normal 1
// - n2;     Triangle normal 2
// - bc;     Barycentric coordinate
// - return; The smoothly interpolated normal.
// This method is unit-tested, so do not change the function signature.
glm::vec3 interpolateNormal(const glm::vec3& n0, const glm::vec3& n1, const glm::vec3& n2, const glm::vec3 bc)
{
    // TODO: implement this function.
    glm::vec3 interpNorm = bc.x * n0 + bc.y * n1 + bc.z * n2;

    return interpNorm;
}

// TODO Standard feature
// Linearly interpolate three texture coordinates using barycentric coordinates.
// - n0;     Triangle texture coordinate 0
// - n1;     Triangle texture coordinate 1
// - n2;     Triangle texture coordinate 2
// - bc;     Barycentric coordinate
// - return; The smoothly interpolated texturre coordinate.
// This method is unit-tested, so do not change the function signature.
glm::vec2 interpolateTexCoord(const glm::vec2& t0, const glm::vec2& t1, const glm::vec2& t2, const glm::vec3 bc)
{
    // TODO: implement this function.
    // Weight of barycentric coordinates times every texture: 3D vector: Bc, (x,y) vectors t0, t1, t2
    // Bc.T * {t0, t1, t2} =>
    return t0 * bc.x + t1 * bc.y + t2 * bc.z;
}
