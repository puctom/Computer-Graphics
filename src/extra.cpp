#include "extra.h"
#include "bvh.h"
#include "light.h"
#include "recursive.h"
#include "shading.h"
#include <framework/trackball.h>
#include <texture.h>

// TODO; Extra feature
// Given the same input as for `renderImage()`, instead render an image with your own implementation
// of Depth of Field. Here, you generate camera rays s.t. a focus point and a thin lens camera model
// are in play, allowing objects to be in and out of focus.
// This method is not unit-tested, but we do expect to find it **exactly here**, and we'd rather
// not go on a hunting expedition for your implementation, so please keep it here!
void renderImageWithDepthOfField(const Scene& scene, const BVHInterface& bvh, const Features& features, const Trackball& camera, Screen& screen)
{
    float apertureSize = features.extra.apertureSize / 2.0f;
    if (!features.extra.enableDepthOfField) {
        return;
    }
    int samples = features.extra.numberOfSamplesDOF;
    //for every pixel we shoow #samples ray from a randomized point
    for (int y = 0; y < screen.resolution().y; y++) {
        for (int x = 0; x != screen.resolution().x; x++) {
            // Assemble useful objects on a per-pixel basis; e.g. a per-thread sampler
            // Note; we seed the sampler for consistenct behavior across frames
            RenderState state = {
                .scene = scene,
                .features = features,
                .bvh = bvh,
                .sampler = { static_cast<uint32_t>(screen.resolution().y * x + y) }
            };
            auto rays = generatePixelRays(state, camera, { x, y }, screen.resolution());
            std::vector<Ray> dofRays;
            for (auto ray : rays) {
                for (int i = 0; i < samples; i++) {
                    Ray ray2 = ray;
                    glm::vec3 convergencePoint = ray2.origin + ray2.direction * features.extra.focalLength / (glm::dot(camera.forward(), ray2.direction) / (glm::length(camera.forward()) * glm::length(ray2.direction)));
                    glm::vec2 rand = state.sampler.next_2d();
                    rand = rand * 2.0f - glm::vec2(1.0f);
                    glm::vec3 r = glm::vec3(0.0f);
                    r += camera.left() * rand.x * apertureSize;
                    r += camera.up() * rand.y * apertureSize;
                    ray2.origin += r;
                    ray2.direction = glm::normalize(convergencePoint - ray2.origin);
                    dofRays.push_back(ray2);
                }


            }
            auto L = renderRays(state, dofRays);
            screen.setPixel(x, y, L);
        }
    }
    
}



// TODO; Extra feature
// Given the same input as for `renderImage()`, instead render an image with your own implementation
// of motion blur. Here, you integrate over a time domain, and not just the pixel's image domain,
// to give objects the appearance of "fast movement".
// This method is not unit-tested, but we do expect to find it **exactly here**, and we'd rather
// not go on a hunting expedition for your implementation, so please keep it here!
void renderImageWithMotionBlur(const Scene& scene, const BVHInterface& bvh, const Features& features, const Trackball& camera, Screen& screen)
{
    if (!features.extra.enableMotionBlur) {
        return;
    }

}

// TODO; Extra feature
// Given a rendered image, compute and apply a bloom post-processing effect to increase bright areas.
// This method is not unit-tested, but we do expect to find it **exactly here**, and we'd rather
// not go on a hunting expedition for your implementation, so please keep it here!
void postprocessImageWithBloom(const Scene& scene, const Features& features, const Trackball& camera, Screen& image)
{
    if (!features.extra.enableBloomEffect) {
        return;
    }

    // ...
}


// TODO; Extra feature
// Given a camera ray (or reflected camera ray) and an intersection, evaluates the contribution of a set of
// glossy reflective rays, recursively evaluating renderRay(..., depth + 1) along each ray, and adding the
// results times material.ks to the current intersection's hit color.
// - state;    the active scene, feature config, bvh, and sampler
// - ray;      camera ray
// - hitInfo;  intersection object
// - hitColor; current color at the current intersection, which this function modifies
// - rayDepth; current recursive ray depth
// This method is not unit-tested, but we do expect to find it **exactly here**, and we'd rather
// not go on a hunting expedition for your implementation, so please keep it here!
void renderRayGlossyComponent(RenderState& state, Ray ray, const HitInfo& hitInfo, glm::vec3& hitColor, int rayDepth)
{
    // Generate an initial specular ray, and base secondary glossies on this ray
    // auto numSamples = state.features.extra.numGlossySamples;
    // ...
}

// TODO; Extra feature
// Given a camera ray (or reflected camera ray) that does not intersect the scene, evaluates the contribution
// along the ray, originating from an environment map. You will have to add support for environment textures
// to the Scene object, and provide a scene with the right data to supply this.
// - state; the active scene, feature config, bvh, and sampler
// - ray;   ray object
// This method is not unit-tested, but we do expect to find it **exactly here**, and we'd rather
// not go on a hunting expedition for your implementation, so please keep it here!
glm::vec3 sampleEnvironmentMap(RenderState& state, Ray ray)
{
    if (state.features.extra.enableEnvironmentMap) {
        // Part of your implementation should go here
        float maxComponent;
        if (abs(ray.direction.x) >= abs(ray.direction.y) && abs(ray.direction.x) >= abs(ray.direction.z)) {
            maxComponent = ray.direction.x;
        }
        else if (abs(ray.direction.y) >= abs(ray.direction.z) && abs(ray.direction.y) >= abs(ray.direction.x)) {
            maxComponent = ray.direction.y;
        } else {
            maxComponent = ray.direction.z;
        }
        bool isPlusSign = maxComponent > 0;
        glm::vec2 texCoords(0.0f);
        const Image *toBeUsed = nullptr;
        if (maxComponent == ray.direction.x) {
            if (isPlusSign) {
                toBeUsed = &state.scene.images[1];
                texCoords.x = - ray.direction.z / ray.direction.x;
                texCoords.y = - ray.direction.y / ray.direction.x;

            } else {
                texCoords.x = - ray.direction.z / ray.direction.x;
                texCoords.y = ray.direction.y / ray.direction.x;
                toBeUsed = &state.scene.images[0];
            }
        }
        else if (maxComponent == ray.direction.y) {
            if (isPlusSign) {
                texCoords.x = ray.direction.x / ray.direction.y;
                texCoords.y = ray.direction.z / ray.direction.y;
                toBeUsed = &state.scene.images[3];
            } else {
                texCoords.x = -ray.direction.x / ray.direction.y;
                texCoords.y = ray.direction.z / ray.direction.y;
                toBeUsed = &state.scene.images[2];
            }
        } else  {
            if (isPlusSign) {
                texCoords.x = ray.direction.x / ray.direction.z;
                texCoords.y = - ray.direction.y / ray.direction.z;
                toBeUsed = &state.scene.images[5];
            } else {
                texCoords.x = ray.direction.x / ray.direction.z;
                texCoords.y = ray.direction.y / ray.direction.z;
                toBeUsed = &state.scene.images[4];            
            }
        }

        texCoords.x = (texCoords.x + 1.0f) / 2.0f;
        texCoords.y = (texCoords.y + 1.0f) / 2.0f;
        return sampleTextureBilinear(*toBeUsed, texCoords);
    } else {
        return glm::vec3(0.f);
    }
}


// TODO: Extra feature
// As an alternative to `splitPrimitivesByMedian`, use a SAH+binning splitting criterion. Refer to
// the `Data Structures` lecture for details on this metric.
// - aabb;       the axis-aligned bounding box around the given triangle set
// - axis;       0, 1, or 2, determining on which axis (x, y, or z) the split must happen
// - primitives; the modifiable range of triangles that requires splitting
// - return;     the split position of the modified range of triangles
// This method is unit-tested, so do not change the function signature.
size_t splitPrimitivesBySAHBin(const AxisAlignedBox& aabb, uint32_t axis, std::span<BVH::Primitive> primitives)
{
    using Primitive = BVH::Primitive;

    return 0; // This is clearly not the solution
}