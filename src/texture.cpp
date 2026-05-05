#include "texture.h"
#include "render.h"
#include <framework/image.h>
#include <iostream>

// TODO: Standard feature
// Given an image, and relevant texture coordinates, sample the texture s.t.
// the nearest texel to the coordinates is acquired from the image.
// - image;    the image object to sample from.
// - texCoord; sample coordinates, generally in [0, 1]
// - return;   the nearest corresponding texel
// This method is unit-tested, so do not change the function signature.
glm::vec3 sampleTextureNearest(const Image& image, const glm::vec2& texCoord)
{
    // TODO: implement this function.
    // Note: the pixels are stored in a 1D array, row-major order. You can convert from (i, j) to
    //       an index using the method seen in the lecture.
    // Note: the center of the first pixel should be at coordinates (0.5, 0.5)
    // Given texcoords, return the corresponding pixel of the image
    // The pixel are stored in a 1D array of row major order
    // you can convert from position (i,j) to an index using the method seen in the lecture
    // Note, the center of the first pixel is at image coordinates (0.5, 0.5)
    int widthPixel = std::floor(texCoord.x * image.width);
    if (widthPixel == image.width) {
        widthPixel--;
    }
    int heightPixel = std::floor(texCoord.y * image.height);
    if (heightPixel == image.height) {
        heightPixel--;
    }
    int resultPixel = heightPixel * image.width + widthPixel;
    return image.pixels[resultPixel];
}
glm::vec3 getPixel(const Image& image, int pixelWidth, int pixelHeight) {
    pixelWidth = (pixelWidth + image.width) % image.width;
    pixelHeight = (pixelHeight + image.height) % image.height;
    return image.pixels[pixelHeight * image.width + pixelWidth];
}
    // TODO: Standard feature
// Given an image, and relevant texture coordinates, sample the texture s.t.
// a bilinearly interpolated texel is acquired from the image.
// - image;    the image object to sample from.
// - texCoord; sample coordinates, generally in [0, 1]
// - return;   the filter of the corresponding texels
// This method is unit-tested, so do not change the function signature.
glm::vec3 sampleTextureBilinear(const Image& image, const glm::vec2& texCoord)
{
    // TODO: implement this function.
    // Note: the pixels are stored in a 1D array, row-major order. You can convert from (i, j) to
    //       an index using the method seen in the lecture.
    // Note: the center of the first pixel should be at coordinates (0.5, 0.5)
    // Given texcoords, return the corresponding pixel of the image
    // The pixel are stored in a 1D array of row major order
    // you can convert from position (i,j) to an index using the method seen in the lecture
    // Note, the center of the first pixel is at image coordinates (0.5, 0.5)
    float widthPixelAct = texCoord.x * image.width;
    float widthPixelFloor = std::round(widthPixelAct - 0.5f);
    bool widthNext;
    if (widthPixelAct - widthPixelFloor > 0.5f) {
        widthNext = true;
    } else {
        widthNext = false;
    }
    float heightPixelAct = texCoord.y * image.height;
    float heightPixelFloor = std::floor(texCoord.y * image.height);
    bool heightNext;
    if (heightPixelAct - heightPixelFloor > 0.5f) {
        heightNext = true;
    } else {
        heightNext = false;
    }
    float widthShort = std::abs(widthPixelFloor + 0.5f - widthPixelAct);
    float heightShort = std::abs(heightPixelFloor + 0.5f - heightPixelAct);
    glm::vec3 result = glm::vec3(0.0f);
    if (heightNext == true && widthNext == true) {
        result += getPixel(image, widthPixelFloor, heightPixelFloor) * ((1 - widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor, heightPixelFloor + 1) * ((1 - widthShort) * (heightShort));
        result += getPixel(image, widthPixelFloor + 1, heightPixelFloor) * ((widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor + 1, heightPixelFloor + 1) * ((widthShort) * (heightShort));
    } else if (heightNext == true && widthNext == false) {
        result += getPixel(image, widthPixelFloor, heightPixelFloor) * ((1 - widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor, heightPixelFloor + 1) * ((1 - widthShort) * (heightShort));
        result += getPixel(image, widthPixelFloor - 1, heightPixelFloor) * ((widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor - 1, heightPixelFloor + 1) * ((widthShort) * (heightShort));
    } else if (heightNext == false && widthNext == true) {
        result += getPixel(image, widthPixelFloor, heightPixelFloor) * ((1 - widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor, heightPixelFloor - 1) * ((1 - widthShort) * (heightShort));
        result += getPixel(image, widthPixelFloor + 1, heightPixelFloor) * ((widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor + 1, heightPixelFloor - 1) * ((widthShort) * (heightShort));
    } else  {
        result += getPixel(image, widthPixelFloor, heightPixelFloor) * ((1 - widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor, heightPixelFloor - 1) * ((1 - widthShort) * (heightShort));
        result += getPixel(image, widthPixelFloor - 1, heightPixelFloor) * ((widthShort) * (1 - heightShort));
        result += getPixel(image, widthPixelFloor - 1, heightPixelFloor - 1) * ((widthShort) * (heightShort));
    }  





    return result;
}