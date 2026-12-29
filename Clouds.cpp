#include "Clouds.h"
#include "GameTypes.h"
#include <math.h>
#include <stdlib.h>

// ============================================================================
// Awan gaya Lab Task 1: bentuk putih rata (flat, tanpa lighting) yang terdiri
// daripada beberapa elips bertindih - besar di tengah atas, dua di tepi.
// Setiap awan sentiasa menghadap kamera (billboard) supaya nampak sama seperti
// lukisan 2D dalam gambar.
// ============================================================================
struct SkyCloud {
    float x, y, z;
    float scale;
    float speed;
    float dir;
    float minX, maxX;
};

static std::vector<SkyCloud> gSkyClouds;

static float frand(float a, float b) {
    return a + ((float)(rand() % 1000) / 999.0f) * (b - a);
}

void initClouds(int count) {
    gSkyClouds.clear();
    for (int i = 0; i < count; ++i) {
        SkyCloud c;
        c.x = frand(-70.0f, 70.0f);
        c.y = frand(24.0f, 38.0f);
        c.z = frand(-70.0f, 70.0f);
        c.scale = frand(2.4f, 4.2f);
        c.speed = frand(0.6f, 1.8f);
        c.dir = (rand() % 2) ? 1.0f : -1.0f;   // bergerak kiri-kanan macam lukisAwan()
        c.minX = -80.0f;
        c.maxX = 80.0f;
        gSkyClouds.push_back(c);
    }
}

void updateClouds(float dt) {
    for (size_t i = 0; i < gSkyClouds.size(); ++i) {
        SkyCloud& c = gSkyClouds[i];
        c.x += c.speed * c.dir * dt;
        if (c.x > c.maxX) { c.x = c.maxX; c.dir = -1.0f; }
        else if (c.x < c.minX) { c.x = c.minX; c.dir = 1.0f; }
    }
}

// Satu elips leper (sfera dipipihkan pada paksi Z)
static void puff(float ox, float oy, float sx, float sy) {
    glPushMatrix();
    glTranslatef(ox, oy, 0.0f);
    glScalef(sx, sy, 0.35f);
    glutSolidSphere(1.0f, 24, 16);
    glPopMatrix();
}

void drawAllClouds() {
    // Kedudukan kamera sebenar (menu guna kamera orbit)
    float camX = gGame.camera.curX;
    float camZ = gGame.camera.curZ;
    if (gGame.state == STATE_MENU) {
        float a = gGame.elapsedTime * 0.22f;
        camX = sinf(a) * 32.0f;
        camZ = cosf(a) * 32.0f;
    }

    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    if (!gGame.isNightMode) glColor3f(1.0f, 1.0f, 1.0f);
    else                    glColor3f(0.30f, 0.36f, 0.52f);

    for (size_t i = 0; i < gSkyClouds.size(); ++i) {
        const SkyCloud& c = gSkyClouds[i];
        float yaw = atan2f(camX - c.x, camZ - c.z) / DEG_TO_RAD;

        glPushMatrix();
        glTranslatef(c.x, c.y, c.z);
        glRotatef(yaw, 0.0f, 1.0f, 0.0f);   // hadap kamera
        glScalef(c.scale, c.scale, c.scale);

        // Susunan sama seperti gambar: kiri, kanan, tengah atas (besar), tengah bawah
        puff(-1.55f, -0.10f, 1.30f, 0.62f);
        puff( 1.55f, -0.10f, 1.30f, 0.62f);
        puff( 0.00f,  0.38f, 1.35f, 0.92f);
        puff( 0.05f, -0.28f, 1.25f, 0.55f);

        glPopMatrix();
    }

    glPopAttrib();
}
