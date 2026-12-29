#include "Lighting.h"
#include "GameTypes.h"
#include <math.h>

void initLighting() {
    glEnable(GL_LIGHTING);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    // Subtle specular sheen across 3D surfaces for crisp shading
    GLfloat matSpec[] = { 0.35f, 0.35f, 0.35f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 32.0f);

    // Subtle atmospheric fog for depth perception
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glHint(GL_FOG_HINT, GL_NICEST);
}

void updateSpotlightTransform() {
    gGame.spotCutoffDeg = gGame.wideSpotlight ? 72.0f : 42.0f;

    if (gGame.spotMode == SPOT_HEADLAMP) {
        float rad = gGame.player.yawDeg * DEG_TO_RAD;
        float fx = -sinf(rad);
        float fz = -cosf(rad);

        // Mounted on front of skateboard, elevated slightly for clean forward illumination
        gGame.spotPos[0] = gGame.player.x + fx * 0.9f;
        gGame.spotPos[1] = gGame.player.y + 1.6f;
        gGame.spotPos[2] = gGame.player.z + fz * 0.9f;
        gGame.spotPos[3] = 1.0f;

        float dx = fx;
        float dy = -0.14f;
        float dz = fz;
        float len = sqrtf(dx * dx + dy * dy + dz * dz);
        gGame.spotDir[0] = dx / len;
        gGame.spotDir[1] = dy / len;
        gGame.spotDir[2] = dz / len;
    } else if (gGame.spotMode == SPOT_LEFT_TOWER) {
        // Lab Task 2 tribute: Left elevated spotlight tracking player area
        gGame.spotPos[0] = -18.0f;
        gGame.spotPos[1] = 15.0f;
        gGame.spotPos[2] = 8.0f;
        gGame.spotPos[3] = 1.0f;

        float dx = gGame.player.x - gGame.spotPos[0];
        float dy = (gGame.player.y + 0.8f) - gGame.spotPos[1];
        float dz = gGame.player.z - gGame.spotPos[2];
        float len = sqrtf(dx * dx + dy * dy + dz * dz);
        if (len < 0.001f) len = 1.0f;
        gGame.spotDir[0] = dx / len;
        gGame.spotDir[1] = dy / len;
        gGame.spotDir[2] = dz / len;
    } else {
        // Lab Task 2 tribute: Right elevated spotlight tracking player area
        gGame.spotPos[0] = 18.0f;
        gGame.spotPos[1] = 15.0f;
        gGame.spotPos[2] = 8.0f;
        gGame.spotPos[3] = 1.0f;

        float dx = gGame.player.x - gGame.spotPos[0];
        float dy = (gGame.player.y + 0.8f) - gGame.spotPos[1];
        float dz = gGame.player.z - gGame.spotPos[2];
        float len = sqrtf(dx * dx + dy * dy + dz * dz);
        if (len < 0.001f) len = 1.0f;
        gGame.spotDir[0] = dx / len;
        gGame.spotDir[1] = dy / len;
        gGame.spotDir[2] = dz / len;
    }
}

void applyLightingAndSky() {
    updateSpotlightTransform();

    if (!gGame.isNightMode) {
        // --- DAY MODE: Bright, well-positioned sunlight & crisp sky ---
        glClearColor(0.46f, 0.76f, 0.98f, 1.0f);

        GLfloat fogCol[] = { 0.58f, 0.82f, 0.98f, 1.0f };
        glFogfv(GL_FOG_COLOR, fogCol);
        glFogf(GL_FOG_START, 55.0f);
        glFogf(GL_FOG_END, 128.0f);

        GLfloat globalAmb[] = { 0.34f, 0.36f, 0.40f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);

        // GL_LIGHT0: Primary warm Sun
        glEnable(GL_LIGHT0);
        GLfloat sunPos[]  = { 30.0f, 52.0f, 26.0f, 0.0f };
        GLfloat sunAmb[]  = { 0.22f, 0.22f, 0.20f, 1.0f };
        GLfloat sunDiff[] = { 1.00f, 0.97f, 0.90f, 1.0f };
        GLfloat sunSpec[] = { 0.90f, 0.88f, 0.80f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, sunPos);
        glLightfv(GL_LIGHT0, GL_AMBIENT,  sunAmb);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  sunDiff);
        glLightfv(GL_LIGHT0, GL_SPECULAR, sunSpec);

        // GL_LIGHT2: Opposite soft cool sky bounce light (eliminates harsh dark shadows)
        glEnable(GL_LIGHT2);
        GLfloat fillPos[]  = { -28.0f, 24.0f, -24.0f, 0.0f };
        GLfloat fillAmb[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
        GLfloat fillDiff[] = { 0.28f, 0.35f, 0.46f, 1.0f };
        GLfloat fillSpec[] = { 0.0f, 0.0f, 0.0f, 1.0f };
        glLightfv(GL_LIGHT2, GL_POSITION, fillPos);
        glLightfv(GL_LIGHT2, GL_AMBIENT,  fillAmb);
        glLightfv(GL_LIGHT2, GL_DIFFUSE,  fillDiff);
        glLightfv(GL_LIGHT2, GL_SPECULAR, fillSpec);
    } else {
        // --- NIGHT SEARCH MODE: Atmospheric moonlit twilight + bright search spotlight ---
        glClearColor(0.04f, 0.06f, 0.14f, 1.0f);

        GLfloat fogCol[] = { 0.05f, 0.07f, 0.16f, 1.0f };
        glFogfv(GL_FOG_COLOR, fogCol);
        glFogf(GL_FOG_START, 38.0f);
        glFogf(GL_FOG_END, 105.0f);

        // Readable cool twilight ambient so the level stays stylish and clear
        GLfloat globalAmb[] = { 0.16f, 0.19f, 0.30f, 1.0f };
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);

        // GL_LIGHT0: Soft cool Moonlight
        glEnable(GL_LIGHT0);
        GLfloat moonPos[]  = { -24.0f, 40.0f, 22.0f, 0.0f };
        GLfloat moonAmb[]  = { 0.08f, 0.10f, 0.16f, 1.0f };
        GLfloat moonDiff[] = { 0.28f, 0.36f, 0.54f, 1.0f };
        GLfloat moonSpec[] = { 0.25f, 0.32f, 0.48f, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, moonPos);
        glLightfv(GL_LIGHT0, GL_AMBIENT,  moonAmb);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  moonDiff);
        glLightfv(GL_LIGHT0, GL_SPECULAR, moonSpec);

        // GL_LIGHT2: Subtle warm neighborhood streetlight fill
        glEnable(GL_LIGHT2);
        GLfloat lampFillPos[]  = { 0.0f, 18.0f, 0.0f, 1.0f };
        GLfloat lampFillDiff[] = { 0.22f, 0.19f, 0.14f, 1.0f };
        GLfloat lampFillAmb[]  = { 0.02f, 0.02f, 0.02f, 1.0f };
        glLightfv(GL_LIGHT2, GL_POSITION, lampFillPos);
        glLightfv(GL_LIGHT2, GL_AMBIENT,  lampFillAmb);
        glLightfv(GL_LIGHT2, GL_DIFFUSE,  lampFillDiff);
        glLightf(GL_LIGHT2, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(GL_LIGHT2, GL_LINEAR_ATTENUATION, 0.03f);
        glLightf(GL_LIGHT2, GL_QUADRATIC_ATTENUATION, 0.001f);
    }

    // --- GL_LIGHT1: Spotlight (Lab Task 2 Mechanic!) ---
    if (gGame.spotlightOn) {
        glEnable(GL_LIGHT1);
        float intensity = gGame.isNightMode ? 1.0f : 0.45f;
        GLfloat spotAmb[]  = { 0.05f * intensity, 0.05f * intensity, 0.04f * intensity, 1.0f };
        GLfloat spotDiff[] = { 1.00f * intensity, 0.96f * intensity, 0.84f * intensity, 1.0f };
        GLfloat spotSpec[] = { 1.00f * intensity, 0.98f * intensity, 0.90f * intensity, 1.0f };

        glLightfv(GL_LIGHT1, GL_POSITION, gGame.spotPos);
        glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, gGame.spotDir);
        glLightfv(GL_LIGHT1, GL_AMBIENT,  spotAmb);
        glLightfv(GL_LIGHT1, GL_DIFFUSE,  spotDiff);
        glLightfv(GL_LIGHT1, GL_SPECULAR, spotSpec);
        glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, gGame.spotCutoffDeg);
        glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, gGame.wideSpotlight ? 2.2f : 5.5f);
        glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.9f);
        glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, gGame.wideSpotlight ? 0.024f : 0.015f);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.0008f);
    } else {
        glDisable(GL_LIGHT1);
    }
}

bool isPointInSpotlight(float px, float py, float pz) {
    if (!gGame.spotlightOn) return false;

    float vx = px - gGame.spotPos[0];
    float vy = py - gGame.spotPos[1];
    float vz = pz - gGame.spotPos[2];
    float dist = sqrtf(vx * vx + vy * vy + vz * vz);

    // Focused beam reaches farther; wide beam covers a broader cone nearby
    float maxRange = (gGame.spotMode == SPOT_HEADLAMP)
        ? (gGame.wideSpotlight ? 20.0f : 28.0f)
        : 45.0f;

    if (dist > maxRange || dist < 0.01f) return false;

    float nx = vx / dist;
    float ny = vy / dist;
    float nz = vz / dist;
    float dot = nx * gGame.spotDir[0] + ny * gGame.spotDir[1] + nz * gGame.spotDir[2];

    // Slightly generous cone margin so gameplay feels responsive and rewarding
    float cosLimit = cosf((gGame.spotCutoffDeg + 4.0f) * DEG_TO_RAD);
    return dot >= cosLimit;
}

void drawSpotlightVisualCone() {
    if (!gGame.spotlightOn || !gGame.isNightMode) return;

    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glDepthMask(GL_FALSE);

    float coneLen = (gGame.spotMode == SPOT_HEADLAMP)
        ? (gGame.wideSpotlight ? 11.0f : 15.0f)
        : 24.0f;
    float halfAngleRad = (gGame.spotCutoffDeg * 0.45f) * DEG_TO_RAD;
    float radius = tanf(halfAngleRad) * coneLen;

    // Build orthonormal basis around spotDir
    float dx = gGame.spotDir[0], dy = gGame.spotDir[1], dz = gGame.spotDir[2];
    float ux = 0.0f, uy = 1.0f, uz = 0.0f;
    if (fabsf(dy) > 0.95f) { ux = 1.0f; uy = 0.0f; uz = 0.0f; }

    // right = normalize(dir x up)
    float rx = dy * uz - dz * uy;
    float ry = dz * ux - dx * uz;
    float rz = dx * uy - dy * ux;
    float rlen = sqrtf(rx * rx + ry * ry + rz * rz);
    rx /= rlen; ry /= rlen; rz /= rlen;

    // trueUp = right x dir
    float tx = ry * dz - rz * dy;
    float ty = rz * dx - rx * dz;
    float tz = rx * dy - ry * dx;

    float sx = gGame.spotPos[0];
    float sy = gGame.spotPos[1];
    float sz = gGame.spotPos[2];

    const int segs = 24;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 0.96f, 0.72f, 0.22f);
    glVertex3f(sx, sy, sz);

    glColor4f(0.85f, 0.92f, 1.0f, 0.0f);
    for (int i = 0; i <= segs; ++i) {
        float a = (2.0f * PI_F * i) / segs;
        float ca = cosf(a) * radius;
        float sa = sinf(a) * radius;
        float bx = sx + dx * coneLen + rx * ca + tx * sa;
        float by = sy + dy * coneLen + ry * ca + ty * sa;
        float bz = sz + dz * coneLen + rz * ca + tz * sa;
        if (by < 0.06f) by = 0.06f;
        glVertex3f(bx, by, bz);
    }
    glEnd();

    glDepthMask(GL_TRUE);
    glPopAttrib();
}
