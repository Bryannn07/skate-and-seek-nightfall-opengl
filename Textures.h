#ifndef TEXTURES_H
#define TEXTURES_H

#include <windows.h>
#include <GL/glut.h>

// Texture identifiers for all 3D and 2D objects
enum TextureId {
    TEX_BRICK_WALL = 0,
    TEX_STUCCO_WALL,
    TEX_CREAM_WALL,
    TEX_ROOF_SHINGLE,
    TEX_ROOF_CLAY,
    TEX_WOOD_DOOR,
    TEX_WINDOW_DAY,
    TEX_WINDOW_NIGHT,
    TEX_ASPHALT,
    TEX_GRASS,
    TEX_SIDEWALK,
    TEX_SKATE_GRIP,
    TEX_SKATE_WOOD,
    TEX_CUBE_TECH,
    TEX_CUBE_PHANTOM,
    TEX_FENCE_WOOD,
    TEX_HUD_BANNER,
    TEX_MINIMAP_BG,
    TEX_COUNT
};

void initAllTextures();
GLuint getTexture(TextureId id);

#endif // TEXTURES_H
