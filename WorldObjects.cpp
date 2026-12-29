#include "WorldObjects.h"
#include "GameTypes.h"
#include "Textures.h"
#include <math.h>

// ============================================================================
// Helper: Draw a Textured 3D Box Centered at Origin with Outward Normals
// ============================================================================
void drawTexturedBox(float w, float h, float d, float uTile, float vTile) {
    float hw = w * 0.5f;
    float hh = h * 0.5f;
    float hd = d * 0.5f;

    glBegin(GL_QUADS);
    // Front (+Z)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f,  0.0f);  glVertex3f(-hw, -hh,  hd);
    glTexCoord2f(uTile, 0.0f);  glVertex3f( hw, -hh,  hd);
    glTexCoord2f(uTile, vTile); glVertex3f( hw,  hh,  hd);
    glTexCoord2f(0.0f,  vTile); glVertex3f(-hw,  hh,  hd);

    // Back (-Z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f,  0.0f);  glVertex3f( hw, -hh, -hd);
    glTexCoord2f(uTile, 0.0f);  glVertex3f(-hw, -hh, -hd);
    glTexCoord2f(uTile, vTile); glVertex3f(-hw,  hh, -hd);
    glTexCoord2f(0.0f,  vTile); glVertex3f( hw,  hh, -hd);

    // Right (+X)
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f,  0.0f);  glVertex3f( hw, -hh,  hd);
    glTexCoord2f(uTile, 0.0f);  glVertex3f( hw, -hh, -hd);
    glTexCoord2f(uTile, vTile); glVertex3f( hw,  hh, -hd);
    glTexCoord2f(0.0f,  vTile); glVertex3f( hw,  hh,  hd);

    // Left (-X)
    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f,  0.0f);  glVertex3f(-hw, -hh, -hd);
    glTexCoord2f(uTile, 0.0f);  glVertex3f(-hw, -hh,  hd);
    glTexCoord2f(uTile, vTile); glVertex3f(-hw,  hh,  hd);
    glTexCoord2f(0.0f,  vTile); glVertex3f(-hw,  hh, -hd);

    // Top (+Y)
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f,  0.0f);  glVertex3f(-hw,  hh,  hd);
    glTexCoord2f(uTile, 0.0f);  glVertex3f( hw,  hh,  hd);
    glTexCoord2f(uTile, vTile); glVertex3f( hw,  hh, -hd);
    glTexCoord2f(0.0f,  vTile); glVertex3f(-hw,  hh, -hd);

    // Bottom (-Y)
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f,  0.0f);  glVertex3f(-hw, -hh, -hd);
    glTexCoord2f(uTile, 0.0f);  glVertex3f( hw, -hh, -hd);
    glTexCoord2f(uTile, vTile); glVertex3f( hw, -hh,  hd);
    glTexCoord2f(0.0f,  vTile); glVertex3f(-hw, -hh,  hd);
    glEnd();
}

// ============================================================================
// Animated 3D Clouds, Sun/Moon & Twinkling Stars (Lab Task 1 Evolution)
// ============================================================================
void drawSkyAndClouds() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);

    // Sun (Day) or Moon + Twinkling Stars (Night)
    glDisable(GL_LIGHTING);
    if (!gGame.isNightMode) {
        // Warm glowing Sun in the upper sky
        glPushMatrix();
        glTranslatef(48.0f, 52.0f, -45.0f);
        glColor3f(1.0f, 0.95f, 0.72f);
        glutSolidSphere(4.2f, 18, 18);
        glPopMatrix();
    } else {
        // Luminous Moon
        glPushMatrix();
        glTranslatef(-44.0f, 48.0f, -45.0f);
        glColor3f(0.88f, 0.93f, 1.0f);
        glutSolidSphere(3.4f, 18, 18);
        glPopMatrix();

        // Twinkling 3D Starfield
        glPointSize(2.5f);
        glBegin(GL_POINTS);
        for (size_t i = 0; i < gGame.stars.size(); ++i) {
            float twinkle = 0.55f + 0.45f * sinf(gGame.elapsedTime * 2.5f + gGame.stars[i].phase);
            glColor3f(0.82f * twinkle, 0.88f * twinkle, 1.0f * twinkle);
            glVertex3f(gGame.stars[i].x, gGame.stars[i].y, gGame.stars[i].z);
        }
        glEnd();
    }

    // Note: Clouds are now rendered uniformly by Clouds.cpp (drawAllClouds)
    glPopAttrib();
}

// ============================================================================
// Environment: Textured Grass, Roads, Plaza, Fences, Trees, Lamps & Towers
// ============================================================================
static void drawRoadStrip(float cx, float cz, float w, float d, bool swapUV) {
    float hw = w * 0.5f;
    float hd = d * 0.5f;
    float y = 0.025f;
    float rep = (swapUV ? w : d) / 8.0f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    if (!swapUV) {
        glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hw, y, cz + hd);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(cx + hw, y, cz + hd);
        glTexCoord2f(1.0f, rep);  glVertex3f(cx + hw, y, cz - hd);
        glTexCoord2f(0.0f, rep);  glVertex3f(cx - hw, y, cz - hd);
    } else {
        glTexCoord2f(0.0f, 0.0f); glVertex3f(cx - hw, y, cz - hd);
        glTexCoord2f(1.0f, 0.0f); glVertex3f(cx - hw, y, cz + hd);
        glTexCoord2f(1.0f, rep);  glVertex3f(cx + hw, y, cz + hd);
        glTexCoord2f(0.0f, rep);  glVertex3f(cx + hw, y, cz - hd);
    }
    glEnd();
}

static void drawSpotlightTower(float x, float z, bool active) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);

    // Concrete base
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_SIDEWALK));
    glColor3f(0.85f, 0.85f, 0.88f);
    glPushMatrix();
    glTranslatef(0.0f, 0.4f, 0.0f);
    drawTexturedBox(2.0f, 0.8f, 2.0f, 1.0f, 1.0f);
    glPopMatrix();

    // Tall steel pole
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.32f, 0.36f, 0.42f);
    glPushMatrix();
    glTranslatef(0.0f, 7.8f, 0.0f);
    glScalef(0.35f, 14.5f, 0.35f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Lamp housing at top
    glPushMatrix();
    glTranslatef(0.0f, 15.0f, 0.0f);
    glColor3f(0.22f, 0.25f, 0.30f);
    glutSolidCube(1.1f);
    if (active) {
        GLfloat emit[] = { 1.0f, 0.95f, 0.65f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
        glColor3f(1.0f, 0.96f, 0.72f);
    } else {
        glColor3f(0.45f, 0.48f, 0.52f);
    }
    glTranslatef(0.0f, -0.55f, 0.0f);
    glutSolidSphere(0.45f, 12, 12);
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glPopMatrix();

    glPopMatrix();
}

void drawEnvironment() {
    glEnable(GL_TEXTURE_2D);

    // 1. Textured Grass Ground Plane (Subdivided for accurate per-vertex Spotlight illumination!)
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_GRASS));
    glColor3f(1.0f, 1.0f, 1.0f);
    const int gridN = 24;
    const float extent = 52.0f;
    const float step = (extent * 2.0f) / gridN;
    const float uvScale = 0.14f;

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (int gz = 0; gz < gridN; ++gz) {
        float z0 = -extent + gz * step;
        float z1 = z0 + step;
        for (int gx = 0; gx < gridN; ++gx) {
            float x0 = -extent + gx * step;
            float x1 = x0 + step;
            glTexCoord2f(x0 * uvScale, z0 * uvScale); glVertex3f(x0, 0.0f, z0);
            glTexCoord2f(x0 * uvScale, z1 * uvScale); glVertex3f(x0, 0.0f, z1);
            glTexCoord2f(x1 * uvScale, z1 * uvScale); glVertex3f(x1, 0.0f, z1);
            glTexCoord2f(x1 * uvScale, z0 * uvScale); glVertex3f(x1, 0.0f, z0);
        }
    }
    glEnd();

    // 2. Textured Concrete Central Plaza (around Lab 2 Layered Cube Monument)
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_SIDEWALK));
    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-14.0f, 0.015f,  10.0f);
    glTexCoord2f(5.0f, 0.0f); glVertex3f( 14.0f, 0.015f,  10.0f);
    glTexCoord2f(5.0f, 5.0f); glVertex3f( 14.0f, 0.015f, -18.0f);
    glTexCoord2f(0.0f, 5.0f); glVertex3f(-14.0f, 0.015f, -18.0f);
    glEnd();

    // 3. Textured Asphalt Neighborhood Skating Roads (Ring road + South/North avenues)
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_ASPHALT));
    glColor3f(1.0f, 1.0f, 1.0f);
    drawRoadStrip(0.0f,  19.0f, 44.0f, 6.4f, true);   // South avenue (player start lane)
    drawRoadStrip(0.0f, -24.0f, 44.0f, 6.4f, true);   // North avenue
    drawRoadStrip(-21.0f, -2.5f, 6.4f, 49.0f, false); // West avenue
    drawRoadStrip( 21.0f, -2.5f, 6.4f, 49.0f, false); // East avenue
    drawRoadStrip(0.0f,  29.0f, 6.4f, 14.0f, false);  // South entry driveway

    // 4. Perimeter Wooden Fence enclosing playable neighborhood
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_FENCE_WOOD));
    glColor3f(0.95f, 0.92f, 0.88f);
    float b = WORLD_HALF_SIZE + 1.2f;
    float fenceLen = b * 2.0f;

    // North & South fences
    glPushMatrix();
    glTranslatef(0.0f, 1.15f, -b);
    drawTexturedBox(fenceLen, 2.3f, 0.35f, 22.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, 1.15f, b);
    drawTexturedBox(fenceLen, 2.3f, 0.35f, 22.0f, 1.0f);
    glPopMatrix();

    // West & East fences
    glPushMatrix();
    glTranslatef(-b, 1.15f, 0.0f);
    drawTexturedBox(0.35f, 2.3f, fenceLen, 22.0f, 1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(b, 1.15f, 0.0f);
    drawTexturedBox(0.35f, 2.3f, fenceLen, 22.0f, 1.0f);
    glPopMatrix();

    // 5. Stylized 3D Trees
    glDisable(GL_TEXTURE_2D);
    for (size_t i = 0; i < gGame.trees.size(); ++i) {
        const Tree& t = gGame.trees[i];
        glPushMatrix();
        glTranslatef(t.x, 0.0f, t.z);
        glScalef(t.scale, t.scale, t.scale);

        // Trunk
        glColor3f(0.42f, 0.27f, 0.16f);
        glPushMatrix();
        glTranslatef(0.0f, 1.2f, 0.0f);
        glScalef(0.55f, 2.4f, 0.55f);
        glutSolidCube(1.0f);
        glPopMatrix();

        // Layered pine foliage
        glColor3f(0.14f, 0.54f, 0.24f);
        glPushMatrix();
        glTranslatef(0.0f, 2.1f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidCone(1.8f, 2.8f, 10, 2);
        glPopMatrix();

        glColor3f(0.18f, 0.64f, 0.28f);
        glPushMatrix();
        glTranslatef(0.0f, 3.6f, 0.0f);
        glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidCone(1.35f, 2.4f, 10, 2);
        glPopMatrix();

        glPopMatrix();
    }

    // 6. Neighborhood Streetlamps (Glow warmly during Night Search Mode)
    for (size_t i = 0; i < gGame.lamps.size(); ++i) {
        const StreetLamp& lp = gGame.lamps[i];
        glPushMatrix();
        glTranslatef(lp.x, 0.0f, lp.z);
        glRotatef(lp.yawDeg, 0.0f, 1.0f, 0.0f);

        // Pole
        glColor3f(0.24f, 0.27f, 0.32f);
        glPushMatrix();
        glTranslatef(0.0f, 2.8f, 0.0f);
        glScalef(0.22f, 5.6f, 0.22f);
        glutSolidCube(1.0f);
        glPopMatrix();

        // Arm
        glPushMatrix();
        glTranslatef(0.0f, 5.45f, 0.65f);
        glScalef(0.16f, 0.16f, 1.35f);
        glutSolidCube(1.0f);
        glPopMatrix();

        // Lamp bulb
        glPushMatrix();
        glTranslatef(0.0f, 5.2f, 1.25f);
        if (gGame.isNightMode) {
            GLfloat emit[] = { 1.0f, 0.85f, 0.45f, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
            glColor3f(1.0f, 0.92f, 0.62f);
        } else {
            glColor3f(0.86f, 0.90f, 0.94f);
        }
        glutSolidSphere(0.32f, 10, 10);
        GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
        glPopMatrix();

        glPopMatrix();
    }

    // 7. Left & Right Lab 2 Spotlight Towers
    drawSpotlightTower(-18.0f, 8.0f, gGame.spotlightOn && gGame.spotMode == SPOT_LEFT_TOWER);
    drawSpotlightTower( 18.0f, 8.0f, gGame.spotlightOn && gGame.spotMode == SPOT_RIGHT_TOWER);
}

// ============================================================================
// Textured 3D Houses (Evolution of Lab Task 1 Houses A & B)
// ============================================================================
static void drawSingleHouse(const House& h) {
    TextureId wallTex = TEX_STUCCO_WALL;
    TextureId roofTex = TEX_ROOF_SHINGLE;
    if (h.style == HOUSE_BRICK_CLAY) {
        wallTex = TEX_BRICK_WALL;
        roofTex = TEX_ROOF_CLAY;
    } else if (h.style == HOUSE_CREAM_SLATE) {
        wallTex = TEX_CREAM_WALL;
        roofTex = TEX_ROOF_SHINGLE;
    }

    float hw = h.width * 0.5f;
    float hd = h.depth * 0.5f;
    float roofH = h.height * 0.55f;
    float overhang = 0.55f;

    glPushMatrix();
    glTranslatef(h.x, 0.0f, h.z);
    glRotatef(h.yawDeg, 0.0f, 1.0f, 0.0f);

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    // 1. Main Textured House Body
    glBindTexture(GL_TEXTURE_2D, getTexture(wallTex));
    glPushMatrix();
    glTranslatef(0.0f, h.height * 0.5f, 0.0f);
    drawTexturedBox(h.width, h.height, h.depth, 2.0f, 1.5f);
    glPopMatrix();

    // 2. Front & Back Triangular Gable Walls
    glBegin(GL_TRIANGLES);
    // Front gable (+Z)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hw, h.height, hd);
    glTexCoord2f(2.0f, 0.0f); glVertex3f( hw, h.height, hd);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, h.height + roofH, hd);

    // Back gable (-Z)
    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hw, h.height, -hd);
    glTexCoord2f(2.0f, 0.0f); glVertex3f(-hw, h.height, -hd);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(0.0f, h.height + roofH, -hd);
    glEnd();

    // 3. Pitched Textured Shingled Roof Slopes with Overhang
    glBindTexture(GL_TEXTURE_2D, getTexture(roofTex));
    float slopeLen = sqrtf((hw + overhang) * (hw + overhang) + roofH * roofH);
    float ny = (hw + overhang) / slopeLen;
    float nx = roofH / slopeLen;

    glBegin(GL_QUADS);
    // Left roof slope
    glNormal3f(-nx, ny, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-(hw + overhang), h.height - 0.15f,  hd + overhang);
    glTexCoord2f(3.0f, 0.0f); glVertex3f(-(hw + overhang), h.height - 0.15f, -(hd + overhang));
    glTexCoord2f(3.0f, 2.0f); glVertex3f(0.0f,             h.height + roofH + 0.08f, -(hd + overhang));
    glTexCoord2f(0.0f, 2.0f); glVertex3f(0.0f,             h.height + roofH + 0.08f,  hd + overhang);

    // Right roof slope
    glNormal3f(nx, ny, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f( hw + overhang, h.height - 0.15f, -(hd + overhang));
    glTexCoord2f(3.0f, 0.0f); glVertex3f( hw + overhang, h.height - 0.15f,  hd + overhang);
    glTexCoord2f(3.0f, 2.0f); glVertex3f(0.0f,           h.height + roofH + 0.08f,  hd + overhang);
    glTexCoord2f(0.0f, 2.0f); glVertex3f(0.0f,           h.height + roofH + 0.08f, -(hd + overhang));
    glEnd();

    // 4. Brick Chimney
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_BRICK_WALL));
    glPushMatrix();
    glTranslatef(hw * 0.45f, h.height + roofH * 0.65f, -hd * 0.3f);
    drawTexturedBox(1.0f, 2.2f, 1.0f, 0.8f, 1.2f);
    glPopMatrix();

    // 5. Textured Red Wooden Front Door (Lab 1 House B tribute!)
    float doorW = h.width * 0.22f;
    float doorH = h.height * 0.52f;
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_WOOD_DOOR));
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-doorW * 0.5f, 0.0f,  hd + 0.04f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f( doorW * 0.5f, 0.0f,  hd + 0.04f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f( doorW * 0.5f, doorH, hd + 0.04f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-doorW * 0.5f, doorH, hd + 0.04f);
    glEnd();

    // Optional concrete porch step
    if (h.hasPorch) {
        glBindTexture(GL_TEXTURE_2D, getTexture(TEX_SIDEWALK));
        glPushMatrix();
        glTranslatef(0.0f, 0.18f, hd + 0.55f);
        drawTexturedBox(doorW * 1.6f, 0.36f, 1.1f, 1.0f, 0.5f);
        glPopMatrix();
    }

    // 6. Textured Windows (Blue in Day Mode, Warm Glowing Gold in Night Mode!)
    glBindTexture(GL_TEXTURE_2D, getTexture(gGame.isNightMode ? TEX_WINDOW_NIGHT : TEX_WINDOW_DAY));
    if (gGame.isNightMode) {
        GLfloat winEmit[] = { 0.85f, 0.68f, 0.28f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, winEmit);
    }

    float winW = h.width * 0.20f;
    float winH = h.height * 0.28f;
    float winY = h.height * 0.58f;
    float winOffsetX = h.width * 0.29f;

    glBegin(GL_QUADS);
    // Front Left Window (matches Lab 1 Tingkap Kiri!)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-winOffsetX - winW * 0.5f, winY - winH * 0.5f, hd + 0.04f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-winOffsetX + winW * 0.5f, winY - winH * 0.5f, hd + 0.04f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-winOffsetX + winW * 0.5f, winY + winH * 0.5f, hd + 0.04f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-winOffsetX - winW * 0.5f, winY + winH * 0.5f, hd + 0.04f);

    // Front Right Window (matches Lab 1 Tingkap Kanan!)
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(winOffsetX - winW * 0.5f, winY - winH * 0.5f, hd + 0.04f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(winOffsetX + winW * 0.5f, winY - winH * 0.5f, hd + 0.04f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(winOffsetX + winW * 0.5f, winY + winH * 0.5f, hd + 0.04f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(winOffsetX - winW * 0.5f, winY + winH * 0.5f, hd + 0.04f);

    // Side Windows (+X & -X) for full 3D visual appeal from every camera angle
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(hw + 0.04f, winY - winH * 0.5f,  winW * 0.55f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(hw + 0.04f, winY - winH * 0.5f, -winW * 0.55f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(hw + 0.04f, winY + winH * 0.5f, -winW * 0.55f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(hw + 0.04f, winY + winH * 0.5f,  winW * 0.55f);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-hw - 0.04f, winY - winH * 0.5f, -winW * 0.55f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-hw - 0.04f, winY - winH * 0.5f,  winW * 0.55f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-hw - 0.04f, winY + winH * 0.5f,  winW * 0.55f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-hw - 0.04f, winY + winH * 0.5f, -winW * 0.55f);
    glEnd();

    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);

    glPopMatrix();
}

void drawHouses() {
    for (size_t i = 0; i < gGame.houses.size(); ++i) {
        drawSingleHouse(gGame.houses[i]);
    }
}

// ============================================================================
// Layered Cube Towers (Lab Task 2 Blue/Red/Green/Yellow Obstacles)
// ============================================================================
void drawTowerBlocks() {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_CUBE_TECH));

    for (size_t i = 0; i < gGame.towerBlocks.size(); ++i) {
        const SolidCubeBlock& b = gGame.towerBlocks[i];
        glPushMatrix();
        glTranslatef(b.x, b.y, b.z);
        glColor3f(b.r, b.g, b.b);
        drawTexturedBox(b.size, b.size, b.size, 1.0f, 1.0f);
        glPopMatrix();
    }
}

// ============================================================================
// Collectible Energy Cubes (Day) & Hidden Spotlight Phantom Cubes (Night)
// ============================================================================
static void drawGroundRing(float x, float z, float radius, float r, float g, float b, float alpha) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(r, g, b, alpha);
    glLineWidth(2.2f);
    glBegin(GL_LINE_LOOP);
    const int segs = 24;
    for (int i = 0; i < segs; ++i) {
        float a = (2.0f * PI_F * i) / segs;
        glVertex3f(x + cosf(a) * radius, 0.06f, z + sinf(a) * radius);
    }
    glEnd();
    glPopAttrib();
}

void drawCollectibles() {
    for (size_t i = 0; i < gGame.collectibles.size(); ++i) {
        const CollectibleCube& c = gGame.collectibles[i];
        if (c.collected) continue;

        float bobY = c.y + 0.25f * sinf(gGame.elapsedTime * 3.0f + c.spinPhase);
        float spinDeg = gGame.elapsedTime * 68.0f + c.spinPhase * 57.3f;

        if (c.kind != CUBE_NIGHT_PHANTOM) {
            // Visible Day Collectible Cubes (Blue, Green, Yellow)
            float r = 0.0f, g = 0.72f, b = 1.0f;
            if (c.kind == CUBE_DAY_GREEN)  { r = 0.15f; g = 0.92f; b = 0.35f; }
            if (c.kind == CUBE_DAY_YELLOW) { r = 1.00f; g = 0.88f; b = 0.12f; }

            drawGroundRing(c.x, c.z, c.size * 0.9f, r, g, b, 0.65f);

            glPushMatrix();
            glTranslatef(c.x, bobY, c.z);
            glRotatef(spinDeg, 0.0f, 1.0f, 0.0f);
            glRotatef(24.0f, 1.0f, 0.0f, 1.0f);

            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, getTexture(TEX_CUBE_TECH));
            GLfloat emit[] = { r * 0.28f, g * 0.28f, b * 0.28f, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
            glColor3f(r, g, b);
            drawTexturedBox(c.size, c.size, c.size, 1.0f, 1.0f);

            GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
            glPopMatrix();
        } else {
            // Hidden Night Phantom Cubes — Revealed by Night Search Spotlight!
            float pulse = 0.5f + 0.5f * sinf(gGame.elapsedTime * 4.5f + c.spinPhase);

            if (c.revealAlpha > 0.15f) {
                // Solidified & Glowing under the Spotlight!
                drawGroundRing(c.x, c.z, c.size * (1.0f + 0.18f * pulse), 0.35f, 0.95f, 1.0f, 0.9f * c.revealAlpha);

                glPushMatrix();
                glTranslatef(c.x, bobY, c.z);
                glRotatef(spinDeg * 1.4f, 0.0f, 1.0f, 0.0f);
                glRotatef(30.0f, 1.0f, 0.0f, 1.0f);

                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, getTexture(TEX_CUBE_PHANTOM));
                GLfloat emit[] = { 0.35f * c.revealAlpha, 0.72f * c.revealAlpha, 0.95f * c.revealAlpha, 1.0f };
                glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
                glColor3f(0.85f, 0.96f, 1.0f);
                float sc = 0.85f + 0.2f * c.revealAlpha;
                drawTexturedBox(c.size * sc, c.size * sc, c.size * sc, 1.0f, 1.0f);

                // Spinning outer energy halo ring
                glDisable(GL_TEXTURE_2D);
                glDisable(GL_LIGHTING);
                glColor4f(0.45f, 0.96f, 1.0f, 0.85f);
                glutWireTorus(0.05f, c.size * 0.95f, 6, 18);
                glEnable(GL_LIGHTING);

                GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
                glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
                glPopMatrix();
            } else {
                // Unrevealed faint ghostly shimmer (stronger hint in Night Mode so player knows where to aim Spotlight)
                float hintAlpha = gGame.isNightMode ? (0.28f + 0.16f * pulse) : 0.14f;
                drawGroundRing(c.x, c.z, c.size * 0.7f, 0.55f, 0.45f, 1.0f, hintAlpha);

                glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
                glDisable(GL_LIGHTING);
                glDisable(GL_TEXTURE_2D);
                glEnable(GL_BLEND);
                glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

                glPushMatrix();
                glTranslatef(c.x, bobY, c.z);
                glRotatef(spinDeg * 0.6f, 0.0f, 1.0f, 0.0f);
                glColor4f(0.55f, 0.75f, 1.0f, hintAlpha);
                glutWireCube(c.size * 0.88f);
                glPopMatrix();

                glPopAttrib();
            }
        }
    }
}

// ============================================================================
// Patrolling Red Hazard Cubes (Lab 2 Red Cubes as Moving Obstacles)
// ============================================================================
void drawHazards() {
    for (size_t i = 0; i < gGame.hazards.size(); ++i) {
        const HazardCube& hz = gGame.hazards[i];

        // Subtle track line on ground so players can read patrol path cleanly
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.85f, 0.22f, 0.22f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
        glVertex3f(hz.startX, 0.05f, hz.startZ);
        glVertex3f(hz.endX,   0.05f, hz.endZ);
        glEnd();
        glPopAttrib();

        // Spinning Textured Red Hazard Cube
        glPushMatrix();
        glTranslatef(hz.x, hz.y, hz.z);
        glRotatef(hz.spinAngle, 0.0f, 1.0f, 0.0f);

        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, getTexture(TEX_CUBE_TECH));
        float warnPulse = 0.22f + 0.18f * sinf(gGame.elapsedTime * 6.0f);
        GLfloat emit[] = { warnPulse, 0.03f, 0.03f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
        glColor3f(0.96f, 0.16f, 0.14f);
        drawTexturedBox(hz.size, hz.size, hz.size, 1.0f, 1.0f);

        // Top warning beacon cap
        glDisable(GL_TEXTURE_2D);
        glTranslatef(0.0f, hz.size * 0.56f, 0.0f);
        glColor3f(1.0f, 0.78f, 0.15f);
        glutSolidSphere(0.18f, 10, 10);

        GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
        glPopMatrix();
    }
}

// ============================================================================
// 3D Player-Controlled Skateboard (Evolution of Lab Task 1 Skateboard)
// ============================================================================
static void drawWheel(float x, float y, float z, float spinDeg) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(spinDeg, 1.0f, 0.0f, 0.0f);

    // Outer tire (dark urethane)
    glColor3f(0.12f, 0.13f, 0.16f);
    glPushMatrix();
    glScalef(0.18f, 0.34f, 0.34f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Inner bright hubcap (makes rotation clearly visible!)
    glColor3f(0.95f, 0.45f, 0.12f);
    glPushMatrix();
    glScalef(0.21f, 0.15f, 0.15f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPopMatrix();
}

void drawSkateboard() {
    const SkateboardPlayer& p = gGame.player;

    // Blink briefly during post-collision invulnerability
    if (p.invulnTimer > 0.0f && ((int)(p.invulnTimer * 14.0f) % 2 == 0)) {
        return;
    }

    // 1. Soft Ground Contact Shadow (scales subtly when jumping!)
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float shadowScale = 1.0f - (p.y * 0.12f);
    if (shadowScale < 0.35f) shadowScale = 0.35f;
    glPushMatrix();
    glTranslatef(p.x, 0.045f, p.z);
    glRotatef(p.yawDeg, 0.0f, 1.0f, 0.0f);
    glColor4f(0.0f, 0.0f, 0.0f, 0.36f * shadowScale);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 16; ++i) {
        float a = (2.0f * PI_F * i) / 16.0f;
        glVertex3f(cosf(a) * 0.65f * shadowScale, 0.0f, sinf(a) * 1.45f * shadowScale);
    }
    glEnd();
    glPopMatrix();
    glPopAttrib();

    // 2. Skateboard 3D Assembly
    glPushMatrix();
    glTranslatef(p.x, p.y + 0.34f, p.z);
    glRotatef(p.yawDeg, 0.0f, 1.0f, 0.0f);
    glRotatef(p.leanAngleDeg, 0.0f, 0.0f, 1.0f);     // Lean smoothly into turns
    glRotatef(p.flipAngleDeg, 0.0f, 0.0f, 1.0f);     // Kickflip spin on Ollie!
    if (!p.onGround) {
        glRotatef(14.0f * (p.vy / 9.0f), 1.0f, 0.0f, 0.0f); // Nose-up Ollie pitch
    }

    // Textured Grip-Tape Top Deck
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_SKATE_GRIP));
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.04f, 0.0f);
    drawTexturedBox(0.82f, 0.07f, 2.05f, 1.0f, 1.0f);
    glPopMatrix();

    // Maple Wood Lower Ply
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_SKATE_WOOD));
    glPushMatrix();
    glTranslatef(0.0f, -0.02f, 0.0f);
    drawTexturedBox(0.84f, 0.07f, 2.02f, 1.0f, 1.0f);
    glPopMatrix();

    // Angled Nose Kick (-Z is forward!)
    glBindTexture(GL_TEXTURE_2D, getTexture(TEX_SKATE_GRIP));
    glPushMatrix();
    glTranslatef(0.0f, 0.10f, -1.20f);
    glRotatef(22.0f, 1.0f, 0.0f, 0.0f);
    drawTexturedBox(0.76f, 0.09f, 0.48f, 1.0f, 0.35f);
    glPopMatrix();

    // Angled Tail Kick (+Z is rear)
    glPushMatrix();
    glTranslatef(0.0f, 0.10f, 1.20f);
    glRotatef(-22.0f, 1.0f, 0.0f, 0.0f);
    drawTexturedBox(0.76f, 0.09f, 0.48f, 1.0f, 0.35f);
    glPopMatrix();

    // Metallic Trucks (Front & Rear Axles)
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.76f, 0.80f, 0.86f);
    glPushMatrix();
    glTranslatef(0.0f, -0.14f, -0.78f);
    glScalef(0.84f, 0.12f, 0.16f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.0f, -0.14f, 0.78f);
    glScalef(0.84f, 0.12f, 0.16f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // 4 Spinning Wheels
    drawWheel(-0.46f, -0.16f, -0.78f, p.wheelSpinDeg);
    drawWheel( 0.46f, -0.16f, -0.78f, p.wheelSpinDeg);
    drawWheel(-0.46f, -0.16f,  0.78f, p.wheelSpinDeg);
    drawWheel( 0.46f, -0.16f,  0.78f, p.wheelSpinDeg);

    // Front Mounted Searchlight / Headlamp Bar (Lights up when Spotlight is ON!)
    glPushMatrix();
    glTranslatef(0.0f, 0.24f, -1.16f);
    glColor3f(0.20f, 0.24f, 0.30f);
    glPushMatrix();
    glScalef(0.46f, 0.16f, 0.24f);
    glutSolidCube(1.0f);
    glPopMatrix();

    if (gGame.spotlightOn) {
        GLfloat emit[] = { 1.0f, 0.96f, 0.70f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emit);
        glColor3f(1.0f, 0.98f, 0.78f);
    } else {
        glColor3f(0.42f, 0.46f, 0.52f);
    }
    glTranslatef(0.0f, 0.0f, -0.12f);
    glutSolidSphere(0.11f, 10, 10);
    GLfloat noEmit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, noEmit);
    glPopMatrix();

    // Rear Speed Boost Thruster Glow when boosting!
    if (p.boosting) {
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glColor4f(0.2f, 0.88f, 1.0f, 0.85f);
        glPushMatrix();
        glTranslatef(0.0f, 0.08f, 1.52f);
        glutSolidCone(0.24f, 0.95f, 10, 2);
        glPopMatrix();
        glPopAttrib();
    }

    glPopMatrix();
}

// ============================================================================
// Interactive Particle Effects (Pickups, Reveals, Jumps, Hits)
// ============================================================================
void drawParticles() {
    if (gGame.particles.empty()) return;

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (size_t i = 0; i < gGame.particles.size(); ++i) {
        const Particle& pt = gGame.particles[i];
        float alpha = pt.life / pt.maxLife;
        glPushMatrix();
        glTranslatef(pt.x, pt.y, pt.z);
        glRotatef(pt.life * 260.0f, 1.0f, 1.0f, 0.0f);
        glColor4f(pt.r, pt.g, pt.b, alpha);
        glutSolidCube(pt.size * (0.4f + 0.6f * alpha));
        glPopMatrix();
    }

    glPopAttrib();
}
