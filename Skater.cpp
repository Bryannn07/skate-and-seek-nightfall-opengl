#include "Skater.h"
#include <math.h>

static void colorBox(float cx, float cy, float cz,
                     float sx, float sy, float sz,
                     float r, float g, float b) {
    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glScalef(sx, sy, sz);
    glColor3f(r, g, b);
    glutSolidCube(1.0f);
    glPopMatrix();
}

static void limb(float ax, float ay, float az,
                 float bx, float by, float bz,
                 float thick, float r, float g, float b) {
    float vx = bx - ax, vy = by - ay, vz = bz - az;
    float L = sqrtf(vx * vx + vy * vy + vz * vz);
    if (L < 0.0001f) return;

    glPushMatrix();
    glTranslatef((ax + bx) * 0.5f, (ay + by) * 0.5f, (az + bz) * 0.5f);

    float axisX = vz, axisZ = -vx;
    float axisLen = sqrtf(axisX * axisX + axisZ * axisZ);
    if (axisLen > 0.0001f) {
        float cosAng = vy / L;
        if (cosAng >  1.0f) cosAng =  1.0f;
        if (cosAng < -1.0f) cosAng = -1.0f;
        float ang = acosf(cosAng) / DEG_TO_RAD;
        glRotatef(ang, axisX, 0.0f, axisZ);
    } else if (vy < 0.0f) {
        glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    }

    glScalef(thick, L, thick);
    glColor3f(r, g, b);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawSkaterCharacter(const SkateboardPlayer& p) {
    // Sync blink with skateboard during post-collision invulnerability
    if (p.invulnTimer > 0.0f && ((int)(p.invulnTimer * 14.0f) % 2 == 0)) {
        return;
    }

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);

    const float deckTop = p.y + 0.34f + 0.08f;

    glPushMatrix();
    glTranslatef(p.x, deckTop, p.z);
    glRotatef(p.yawDeg, 0.0f, 1.0f, 0.0f);
    glRotatef(p.leanAngleDeg * 0.7f, 0.0f, 0.0f, 1.0f);

    float speedN = fabsf(p.speed) / 24.5f;
    if (speedN > 1.0f) speedN = 1.0f;
    float crouch = 0.05f * speedN + (p.onGround ? 0.0f : 0.14f);

    const float skinR = 0.96f, skinG = 0.78f, skinB = 0.62f;
    const float shirtR = 1.00f, shirtG = 0.55f, shirtB = 0.10f;
    const float pantR = 0.16f,  pantG = 0.28f,  pantB = 0.55f;
    const float shoeR = 0.95f,  shoeG = 0.95f,  shoeB = 0.97f;

    const float footY = 0.06f;
    const float footZ = 0.52f;
    float hipY = footY + 0.70f - crouch;

    // Kasut
    colorBox(0.05f, footY, -footZ, 0.46f, 0.12f, 0.22f, shoeR, shoeG, shoeB);
    colorBox(0.05f, footY,  footZ, 0.46f, 0.12f, 0.22f, shoeR, shoeG, shoeB);

    // Kaki
    float kneeY = footY + 0.36f - crouch * 0.4f;
    float kneeX = 0.10f + crouch * 0.9f;
    limb(0.0f, footY + 0.06f, -footZ, kneeX, kneeY, -footZ * 0.62f, 0.22f, pantR, pantG, pantB);
    limb(kneeX, kneeY, -footZ * 0.62f, 0.0f, hipY, -0.15f,         0.23f, pantR, pantG, pantB);
    limb(0.0f, footY + 0.06f,  footZ, kneeX, kneeY,  footZ * 0.62f, 0.22f, pantR, pantG, pantB);
    limb(kneeX, kneeY,  footZ * 0.62f, 0.0f, hipY,  0.15f,         0.23f, pantR, pantG, pantB);

    // Badan
    float torsoH = 0.62f;
    float torsoY = hipY + torsoH * 0.5f;
    colorBox(0.0f, torsoY, 0.0f, 0.28f, torsoH, 0.50f, shirtR, shirtG, shirtB);
    colorBox(0.0f, hipY + 0.03f, 0.0f, 0.30f, 0.07f, 0.52f, 0.12f, 0.12f, 0.14f);

    // Tangan
    float shoulderY = hipY + torsoH - 0.10f;
    float sway = p.leanAngleDeg * 0.02f;
    float handY = shoulderY - 0.18f + (p.onGround ? 0.0f : 0.22f);
    limb(0.0f, shoulderY, -0.28f, 0.05f, handY + sway, -0.78f, 0.16f, shirtR, shirtG, shirtB);
    limb(0.0f, shoulderY,  0.28f, 0.05f, handY - sway,  0.78f, 0.16f, shirtR, shirtG, shirtB);
    colorBox(0.05f, handY + sway, -0.80f, 0.15f, 0.15f, 0.15f, skinR, skinG, skinB);
    colorBox(0.05f, handY - sway,  0.80f, 0.15f, 0.15f, 0.15f, skinR, skinG, skinB);

    // Kepala
    float headY = hipY + torsoH + 0.26f;
    colorBox(0.0f, hipY + torsoH + 0.04f, 0.0f, 0.12f, 0.10f, 0.12f, skinR, skinG, skinB);
    colorBox(0.0f, headY, 0.0f, 0.34f, 0.36f, 0.34f, skinR, skinG, skinB);

    // Mata & mulut
    colorBox(-0.07f, headY + 0.03f, -0.175f, 0.06f, 0.07f, 0.02f, 0.08f, 0.08f, 0.10f);
    colorBox( 0.07f, headY + 0.03f, -0.175f, 0.06f, 0.07f, 0.02f, 0.08f, 0.08f, 0.10f);
    colorBox(0.0f, headY - 0.09f, -0.175f, 0.12f, 0.025f, 0.02f, 0.65f, 0.22f, 0.22f);

    // Topi
    colorBox(0.0f, headY + 0.20f, 0.0f, 0.38f, 0.14f, 0.38f, 0.90f, 0.14f, 0.14f);
    colorBox(0.0f, headY + 0.14f, -0.26f, 0.34f, 0.04f, 0.22f, 0.75f, 0.10f, 0.10f);

    glPopMatrix();
    glPopAttrib();
}
