// Put your includes here
#include "bvh.h"
#include "render.h"
#include "sampler.h"
#include "scene.h"
#include "shading.h"
#include <limits>
#include <iostream>

// Suppress warnings in third-party code.
#include <framework/disable_all_warnings.h>
DISABLE_WARNINGS_PUSH()
#include <catch2/catch_all.hpp>
#include <glm/glm.hpp>
#include <intersect.h>
DISABLE_WARNINGS_POP()

// In this file you can add your own unit tests using the Catch2 library.
// You can find the documentation of Catch2 at the following link:
// https://github.com/catchorg/Catch2/blob/devel/docs/assertions.md
//
// These tests are only to help you verify that your code is correct.
// You don't have to hand them in; we will not consider them when grading.
//
bool approximatelyEqual(double a, double b, double precision = 0.00001f)
{
    return std::abs(a - b) < precision;
}
// Add your tests here, if you want :D
TEST_CASE("Linear Gradient sample desc")
{
    LinearGradient lg1;
    LinearGradient::Component component[5];
    for (int i = 0; i < 5; i++) {
        component[i].t = 1.0f - 0.2f * i;
        component[i].color = glm::vec3(0.1f, 0.1f, 0.1f) * (5.0f - i); 
        lg1.components.push_back(component[i]);
    }
    /*
    My understanding:
    we pass ti = 0.25, nearest ones are: component[0].t = 0.2, component[1].t = 0.4
    We need to interpolate these two, first one with weight 0.15/0.20, second one with 0.05/0.20.
    The resulting color is then 0.15/0.20 * 0.1 +  0.15/0.20 * 0.2 = 0.125
    */
    CHECK(approximatelyEqual(lg1.sample(0.25f).x, 0.125f));
    CHECK(lg1.components[0].t == 1.0f);
    // Add your own tests here...
}

TEST_CASE("Linear Gradient sample asc")
{
    LinearGradient lg1;
    LinearGradient::Component component[5];
    for (int i = 0; i < 5; i++) {
        component[i].t = 0.2f + 0.2f * i;
        component[i].color = glm::vec3(0.1f, 0.1f, 0.1f) * (1.0f + i);
        lg1.components.push_back(component[i]);
    }
    /*
    My understanding:
    we pass ti = 0.25, nearest ones are: component[0].t = 0.2, component[1].t = 0.4
    We need to interpolate these two, first one with weight 0.15/0.20, second one with 0.05/0.20.
    The resulting color is then 0.15/0.20 * 0.1 +  0.15/0.20 * 0.2 = 0.125
    */
    CHECK(approximatelyEqual(lg1.sample(0.25f).x, 0.125f));
    CHECK(lg1.components[0].t == 0.2f);
    // Add your own tests here...
}

TEST_CASE("Intersect with sphere")
{
    const Sphere sphere = {
        .center = glm::vec3(0.0f),
        .radius = 1
    };
    Ray ray = {
        .origin = glm::vec3(0.0f, 0.0f, 2.0f),
        .direction = glm::vec3(0.0f, 0.0f, -1.0f )
    };
    HitInfo hitInfo;
    float oldT = ray.t;
    intersectRayWithShape(sphere, ray, hitInfo);
    float newT = ray.t;
    CHECK(approximatelyEqual(newT, 1.0f));
}
TEST_CASE("Intersect with aabb")
{
    const AxisAlignedBox aabb = {
        .lower = glm::vec3(-1.0f, -1.0f, 0.0f),
        .upper = glm::vec3(1.0f, 1.0f, 1.0f),
    };
    Ray ray = {
        .origin = glm::vec3(0.90f, 0.90f, 2.0f),
        .direction = glm::vec3(0.0f, 0.0f, -1.0f)
    };
    HitInfo hitInfo;
    float oldT = ray.t;
    intersectRayWithShape(aabb, ray);
    float newT = ray.t;
    CHECK(approximatelyEqual(newT, 1.0f));
}
// The below tests are not "good" unit tests. They don't actually test correctness.
// They simply exist for demonstrative purposes. As they interact with the interfaces
// (scene, bvh_interface, etc), they allow you to verify that you haven't broken
// our grading interface. They should compile without changes. If they do
// not compile, neither will our grading tests!
TEST_CASE("InterfaceTest")
{
    // Setup a RenderState object with some defaults
    Features features = {
        .enableShading = true,
        .enableAccelStructure = false, // BVH is not actually active r.n.
        .shadingModel = ShadingModel::Lambertian
    };
    Scene scene = loadScenePrebuilt(SceneType::CornellBox, DATA_DIR);
    BVH bvh(scene, features);
    RenderState state = { .scene = scene, .features = features, .bvh = bvh, .sampler = {} };

    SECTION("BVH generation")
    {
        // There's something in here?
        CHECK(!state.bvh.primitives().empty());
    }

    SECTION("BVH traversal")
    {
        Ray ray = { .origin = glm::vec3(0), .direction = glm::vec3(1) };
        HitInfo hitInfo;

        // Hit something?
        CHECK(state.bvh.intersect(state, ray, hitInfo));
        CHECK(ray.t != std::numeric_limits<float>::max());
    }

    SECTION("Hit shading")
    {
        Ray ray = { .origin = glm::vec3(0), .direction = glm::vec3(1) };
        HitInfo hitInfo;
        state.bvh.intersect(state, ray, hitInfo);

        // Shaded something?
        glm::vec3 Lo = computeShading(state, ray.direction, -ray.direction, glm::vec3(1), hitInfo);
        CHECK(glm::any(glm::notEqual(Lo, glm::vec3(0))));
    }
}
