#include "HUD.h"
#include "GameTypes.h"
#include "Textures.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

// ============================================================================
// 2D Drawing Helpers (Orthographic Projection)
// ============================================================================
static void begin2D() {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, (double)gGame.windowWidth, 0.0, (double)gGame.windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();
}

static void end2D() {
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopAttrib();
}

static void drawRect2D(float x, float y, float w, float h, float r, float g, float b, float a) {
    glDisable(GL_TEXTURE_2D);
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x,     y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x,     y + h);
    glEnd();
}

static void drawTexturedRect2D(float x, float y, float w, float h, TextureId tex, float alpha = 0.92f) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, getTexture(tex));
    glColor4f(1.0f, 1.0f, 1.0f, alpha);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(x,     y);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(x + w, y);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(x + w, y + h);
    glTexCoord2f(0.0f, 1.0f); glVertex2f(x,     y + h);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

static void drawText2D(float x, float y, const char* text, void* font, float r, float g, float b) {
    glDisable(GL_TEXTURE_2D);
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (const char* p = text; *p; ++p) {
        glutBitmapCharacter(font, *p);
    }
}

static int measureTextWidth(const char* text, void* font) {
    int width = 0;
    for (const char* p = text; *p; ++p) {
        width += glutBitmapWidth(font, *p);
    }
    return width;
}

static void drawCenteredText2D(float cx, float y, const char* text, void* font, float r, float g, float b) {
    int w = measureTextWidth(text, font);
    drawText2D(cx - w * 0.5f, y, text, font, r, g, b);
}

// 2D Heart Icon for Health Display
static void drawHeart2D(float cx, float cy, float size, bool filled) {
    glDisable(GL_TEXTURE_2D);
    if (filled) {
        glColor4f(0.98f, 0.24f, 0.30f, 1.0f);
    } else {
        glColor4f(0.35f, 0.38f, 0.46f, 0.65f);
    }
    glBegin(GL_POLYGON);
    glVertex2f(cx, cy - size * 0.85f);
    glVertex2f(cx - size * 0.90f, cy + size * 0.15f);
    glVertex2f(cx - size * 0.55f, cy + size * 0.72f);
    glVertex2f(cx, cy + size * 0.32f);
    glVertex2f(cx + size * 0.55f, cy + size * 0.72f);
    glVertex2f(cx + size * 0.90f, cy + size * 0.15f);
    glEnd();
}

// ============================================================================
// Textured 2D Minimap / Radar (Bottom-Right Corner)
// ============================================================================
static void drawMinimap2D() {
    float mapSize = 166.0f;
    float mx = (float)gGame.windowWidth - mapSize - 16.0f;
    float my = 44.0f;
    float pad = 10.0f;
    float inner = mapSize - pad * 2.0f;

    // Textured 2D Radar Frame
    drawTexturedRect2D(mx, my, mapSize, mapSize, TEX_MINIMAP_BG, 0.92f);

    auto worldToMapX = [&](float wx) {
        return mx + pad + ((wx + WORLD_HALF_SIZE) / (2.0f * WORLD_HALF_SIZE)) * inner;
    };
    auto worldToMapY = [&](float wz) {
        // -Z (North) at top of minimap
        return my + pad + ((WORLD_HALF_SIZE - wz) / (2.0f * WORLD_HALF_SIZE)) * inner;
    };

    float scale = inner / (2.0f * WORLD_HALF_SIZE);

    // Houses on minimap
    for (size_t i = 0; i < gGame.houses.size(); ++i) {
        const House& h = gGame.houses[i];
        float hx = worldToMapX(h.x);
        float hy = worldToMapY(h.z);
        float hw = h.width * scale;
        float hd = h.depth * scale;
        drawRect2D(hx - hw * 0.5f, hy - hd * 0.5f, hw, hd, 0.65f, 0.72f, 0.82f, 0.75f);
    }

    // Lab 2 Central Monument region
    float cx = worldToMapX(0.0f);
    float cy = worldToMapY(-4.5f);
    drawRect2D(cx - 10.0f, cy - 10.0f, 20.0f, 20.0f, 0.85f, 0.75f, 0.25f, 0.30f);

    // Remaining Collectible Cubes
    glDisable(GL_TEXTURE_2D);
    for (size_t i = 0; i < gGame.collectibles.size(); ++i) {
        const CollectibleCube& c = gGame.collectibles[i];
        if (c.collected) continue;
        float px = worldToMapX(c.x);
        float py = worldToMapY(c.z);

        if (c.kind == CUBE_NIGHT_PHANTOM) {
            float pulse = 0.55f + 0.45f * sinf(gGame.elapsedTime * 5.0f + c.spinPhase);
            float alpha = gGame.isNightMode ? (0.55f + 0.45f * pulse) : 0.28f;
            drawRect2D(px - 3.0f, py - 3.0f, 6.0f, 6.0f, 0.45f, 0.95f, 1.0f, alpha);
        } else if (c.kind == CUBE_DAY_BLUE) {
            drawRect2D(px - 2.5f, py - 2.5f, 5.0f, 5.0f, 0.1f, 0.72f, 1.0f, 0.95f);
        } else if (c.kind == CUBE_DAY_GREEN) {
            drawRect2D(px - 2.5f, py - 2.5f, 5.0f, 5.0f, 0.2f, 0.95f, 0.35f, 0.95f);
        } else {
            drawRect2D(px - 2.5f, py - 2.5f, 5.0f, 5.0f, 1.0f, 0.88f, 0.12f, 0.95f);
        }
    }

    // Patrolling Red Hazard Cubes
    for (size_t i = 0; i < gGame.hazards.size(); ++i) {
        float hx = worldToMapX(gGame.hazards[i].x);
        float hy = worldToMapY(gGame.hazards[i].z);
        drawRect2D(hx - 3.0f, hy - 3.0f, 6.0f, 6.0f, 1.0f, 0.20f, 0.18f, 1.0f);
    }

    // Player Skateboard Arrow + Spotlight Cone Wedge
    float plx = worldToMapX(gGame.player.x);
    float ply = worldToMapY(gGame.player.z);
    float yawRad = gGame.player.yawDeg * DEG_TO_RAD;
    // Forward in world is (-sin(yaw), -cos(yaw)); on minimap +Y is -Z
    float fx = -sinf(yawRad);
    float fy =  cosf(yawRad);
    float rx =  cosf(yawRad);
    float ry =  sinf(yawRad);

    if (gGame.spotlightOn && gGame.spotMode == SPOT_HEADLAMP) {
        float coneDist = gGame.wideSpotlight ? 22.0f : 32.0f;
        float halfRad = gGame.spotCutoffDeg * 0.55f * DEG_TO_RAD;
        float ca = cosf(halfRad), sa = sinf(halfRad);
        float lx = fx * ca - fy * sa;
        float ly = fx * sa + fy * ca;
        float rrx = fx * ca + fy * sa;
        float rry = -fx * sa + fy * ca;

        glColor4f(1.0f, 0.95f, 0.55f, gGame.isNightMode ? 0.32f : 0.15f);
        glBegin(GL_TRIANGLES);
        glVertex2f(plx, ply);
        glVertex2f(plx + lx * coneDist,  ply + ly * coneDist);
        glVertex2f(plx + rrx * coneDist, ply + rry * coneDist);
        glEnd();
    }

    // Player triangle
    glColor3f(1.0f, 0.62f, 0.15f);
    glBegin(GL_TRIANGLES);
    glVertex2f(plx + fx * 7.5f, ply + fy * 7.5f);
    glVertex2f(plx - fx * 4.5f - rx * 4.5f, ply - fy * 4.5f - ry * 4.5f);
    glVertex2f(plx - fx * 4.5f + rx * 4.5f, ply - fy * 4.5f + ry * 4.5f);
    glEnd();

    drawText2D(mx + 10.0f, my + mapSize + 5.0f, "NEIGHBORHOOD RADAR", GLUT_BITMAP_HELVETICA_12, 0.72f, 0.92f, 1.0f);
}

// ============================================================================
// In-Game HUD Bars & Status Indicators
// ============================================================================
static void drawGameplayHUD() {
    float W = (float)gGame.windowWidth;
    float H = (float)gGame.windowHeight;
    char buf[160];

    // Screen edge flashes on hit or pickup
    if (gGame.damageFlashTimer > 0.0f) {
        float a = gGame.damageFlashTimer * 0.45f;
        drawRect2D(0, 0, W, H, 1.0f, 0.12f, 0.12f, a);
    } else if (gGame.pickupFlashTimer > 0.0f) {
        float a = gGame.pickupFlashTimer * 0.18f;
        drawRect2D(0, 0, W, H, 0.25f, 0.95f, 1.0f, a);
    }

    // Top Textured 2D HUD Bar
    float topBarH = 68.0f;
    drawTexturedRect2D(10.0f, H - topBarH - 8.0f, W - 20.0f, topBarH, TEX_HUD_BANNER, 0.88f);

    // Left Section: Score & Combo
    sprintf(buf, "SCORE: %d", gGame.score);
    drawText2D(26.0f, H - 34.0f, buf, GLUT_BITMAP_HELVETICA_18, 1.0f, 0.95f, 0.55f);

    if (gGame.combo > 1) {
        sprintf(buf, "COMBO x%d!", gGame.combo);
        drawText2D(26.0f, H - 58.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.35f, 1.0f, 0.85f);
    } else {
        sprintf(buf, "BEST: %d", gGame.highScore);
        drawText2D(26.0f, H - 58.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.72f, 0.82f, 0.92f);
    }

    // Center-Left: Cube Collectibles Progress
    sprintf(buf, "DAY CUBES: %d / %d", gGame.collectedDayCubes, gGame.totalDayCubes);
    drawText2D(W * 0.24f, H - 34.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.55f, 0.96f, 0.65f);

    sprintf(buf, "NIGHT PHANTOM: %d / %d", gGame.collectedNightCubes, gGame.totalNightCubes);
    drawText2D(W * 0.24f, H - 56.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.52f, 0.92f, 1.0f);

    // Center: Countdown Timer
    int secs = (int)ceilf(gGame.timeRemaining);
    if (secs < 0) secs = 0;
    sprintf(buf, "TIME  %02d:%02d", secs / 60, secs % 60);
    bool lowTime = (gGame.timeRemaining < 30.0f);
    drawCenteredText2D(W * 0.54f, H - 36.0f, buf, GLUT_BITMAP_HELVETICA_18,
                       lowTime ? 1.0f : 1.0f, lowTime ? 0.35f : 1.0f, lowTime ? 0.28f : 1.0f);

    const char* camLabel = (gGame.camera.mode == CAM_FOLLOW) ? "CAM: FOLLOW" :
                           (gGame.camera.mode == CAM_FREE)   ? "CAM: FREE (LAB 2)" : "CAM: OVERHEAD";
    drawCenteredText2D(W * 0.54f, H - 58.0f, camLabel, GLUT_BITMAP_HELVETICA_12, 0.75f, 0.86f, 0.96f);

    // Right Section: Mode, Spotlight Status & Hearts
    const char* spotSrc = (gGame.spotMode == SPOT_HEADLAMP) ? "BOARD" :
                          (gGame.spotMode == SPOT_LEFT_TOWER) ? "LEFT TOWER" : "RIGHT TOWER";
    sprintf(buf, "%s | SPOT: %s (%d deg %s)",
            gGame.isNightMode ? "NIGHT SEARCH" : "DAY MODE",
            gGame.spotlightOn ? "ON" : "OFF",
            (int)gGame.spotCutoffDeg,
            spotSrc);
    drawText2D(W * 0.67f, H - 33.0f, buf, GLUT_BITMAP_HELVETICA_12,
               gGame.isNightMode ? 0.60f : 1.0f,
               gGame.isNightMode ? 0.88f : 0.92f,
               gGame.isNightMode ? 1.0f : 0.45f);

    // Hearts + Boost Meter
    for (int i = 0; i < MAX_LIVES; ++i) {
        drawHeart2D(W * 0.68f + i * 24.0f, H - 54.0f, 8.5f, i < gGame.lives);
    }

    // Boost Stamina Bar
    float barX = W * 0.78f;
    float barY = H - 60.0f;
    float barW = W - barX - 24.0f;
    if (barW > 130.0f) barW = 130.0f;
    if (barW > 45.0f) {
        drawText2D(barX, barY + 13.0f, "BOOST", GLUT_BITMAP_HELVETICA_10, 0.68f, 0.92f, 1.0f);
        drawRect2D(barX, barY, barW, 9.0f, 0.12f, 0.18f, 0.28f, 0.9f);
        float fillW = barW * (gGame.player.boostEnergy / 100.0f);
        drawRect2D(barX + 1.0f, barY + 1.0f, fillW > 2.0f ? fillW - 2.0f : 0.0f, 7.0f,
                   0.18f, 0.85f, 1.0f, 0.95f);
    }

    // Dynamic Status / Objective Notification Banner
    if (gGame.statusBannerTimer > 0.0f && !gGame.statusBanner.empty()) {
        float bw = (float)measureTextWidth(gGame.statusBanner.c_str(), GLUT_BITMAP_HELVETICA_18) + 42.0f;
        float bx = (W - bw) * 0.5f;
        float by = H - topBarH - 54.0f;
        drawRect2D(bx, by, bw, 34.0f, 0.06f, 0.12f, 0.22f, 0.86f);
        drawCenteredText2D(W * 0.5f, by + 11.0f, gGame.statusBanner.c_str(),
                           GLUT_BITMAP_HELVETICA_18, 0.45f, 0.98f, 1.0f);
    } else if (gGame.collectedDayCubes == gGame.totalDayCubes && !gGame.isNightMode &&
               gGame.collectedNightCubes < gGame.totalNightCubes) {
        const char* tip = "All Day Cubes Collected! Press [N] for Night Search Mode & Spotlight [F]!";
        float bw = (float)measureTextWidth(tip, GLUT_BITMAP_HELVETICA_12) + 32.0f;
        drawRect2D((W - bw) * 0.5f, H - topBarH - 44.0f, bw, 26.0f, 0.12f, 0.16f, 0.34f, 0.88f);
        drawCenteredText2D(W * 0.5f, H - topBarH - 35.0f, tip, GLUT_BITMAP_HELVETICA_12, 0.55f, 0.96f, 1.0f);
    }

    // Bottom Compact Controls Legend Bar
    drawRect2D(0.0f, 0.0f, W, 30.0f, 0.04f, 0.07f, 0.13f, 0.84f);
    drawCenteredText2D(W * 0.5f, 10.0f,
        "WASD: Skate  |  SPACE: Ollie Jump  |  E: Boost  |  N: Day/Night  |  F: Spotlight  |  T: 42/72 Beam  |  1/2/3: Spot Source  |  ARROWS: Cam  |  C: Cam Mode  |  X: Reset Cam  |  P: Pause",
        GLUT_BITMAP_HELVETICA_12, 0.84f, 0.90f, 0.96f);

    // Live 2D Minimap
    drawMinimap2D();
}

// ============================================================================
// Start Menu, Pause, Victory & Game Over Overlays
// ============================================================================
static void drawMenuOverlay() {
    float W = (float)gGame.windowWidth;
    float H = (float)gGame.windowHeight;
    float cx = W * 0.5f;
    float cy = H * 0.5f;

    drawRect2D(0, 0, W, H, 0.02f, 0.05f, 0.12f, 0.48f);

    float cardW = 640.0f;
    float cardH = 420.0f;
    drawTexturedRect2D(cx - cardW * 0.5f, cy - cardH * 0.5f, cardW, cardH, TEX_HUD_BANNER, 0.94f);

    drawCenteredText2D(cx, cy + 160.0f, "SKATE & SEEK: NIGHTFALL", GLUT_BITMAP_TIMES_ROMAN_24, 1.0f, 0.92f, 0.45f);
    drawCenteredText2D(cx, cy + 130.0f, "3D OpenGL Neighborhood Game  |  IM32303 Computer Graphics", GLUT_BITMAP_HELVETICA_12, 0.58f, 0.92f, 1.0f);

    drawRect2D(cx - 280.0f, cy + 114.0f, 560.0f, 2.0f, 0.35f, 0.85f, 1.0f, 0.55f);

    // Clear Goal & Rules (Rubric E!)
    float lx = cx - 270.0f;
    drawText2D(lx, cy + 86.0f, "MISSION & RULES:", GLUT_BITMAP_HELVETICA_18, 0.45f, 0.98f, 0.72f);
    drawText2D(lx, cy + 58.0f, "1. Skate through the 3D neighborhood & Lab 2 Layered Cube Monument.", GLUT_BITMAP_HELVETICA_12, 0.94f, 0.96f, 0.98f);
    drawText2D(lx, cy + 36.0f, "2. Collect all 10 Day Cubes (Blue +100, Green +150, Yellow +200).", GLUT_BITMAP_HELVETICA_12, 0.94f, 0.96f, 0.98f);
    drawText2D(lx, cy + 14.0f, "3. Press [N] for NIGHT SEARCH MODE & shine Spotlight [F] to reveal 6 Hidden Phantom Cubes (+300)!", GLUT_BITMAP_HELVETICA_12, 0.55f, 0.95f, 1.0f);
    drawText2D(lx, cy - 8.0f,  "4. Dodge or Ollie-Jump [SPACE] over patrolling Red Hazard Cubes. Collect all 16 before time runs out!", GLUT_BITMAP_HELVETICA_12, 1.0f, 0.76f, 0.65f);

    drawRect2D(cx - 280.0f, cy - 28.0f, 560.0f, 1.5f, 0.35f, 0.85f, 1.0f, 0.35f);

    drawText2D(lx, cy - 54.0f, "CONTROLS:", GLUT_BITMAP_HELVETICA_18, 1.0f, 0.88f, 0.42f);
    drawText2D(lx, cy - 80.0f, "W/A/S/D: Skate & Steer   |   SPACE: Ollie Jump & Kickflip   |   E: Speed Boost", GLUT_BITMAP_HELVETICA_12, 0.90f, 0.94f, 0.98f);
    drawText2D(lx, cy - 102.0f,"N: Day/Night Search   |   F: Spotlight On/Off   |   T: Beam 42/72 deg   |   1/2/3: Spot Position", GLUT_BITMAP_HELVETICA_12, 0.90f, 0.94f, 0.98f);
    drawText2D(lx, cy - 124.0f,"ARROWS: Orbit/Move Camera   |   C: Camera Mode   |   X: Reset Camera   |   P: Pause   |   Q: Quit", GLUT_BITMAP_HELVETICA_12, 0.90f, 0.94f, 0.98f);

    float pulse = 0.65f + 0.35f * sinf(gGame.elapsedTime * 5.0f);
    drawCenteredText2D(cx, cy - 176.0f, ">>> PRESS [ENTER] OR [SPACE] TO START SKATING <<<",
                       GLUT_BITMAP_HELVETICA_18, 0.40f * pulse + 0.55f, 1.0f, 0.55f * pulse + 0.35f);
}

static void drawPauseOverlay() {
    float W = (float)gGame.windowWidth;
    float H = (float)gGame.windowHeight;
    float cx = W * 0.5f;
    float cy = H * 0.5f;

    drawRect2D(0, 0, W, H, 0.0f, 0.02f, 0.08f, 0.55f);
    drawTexturedRect2D(cx - 210.0f, cy - 100.0f, 420.0f, 200.0f, TEX_HUD_BANNER, 0.94f);

    drawCenteredText2D(cx, cy + 48.0f, "GAME PAUSED", GLUT_BITMAP_TIMES_ROMAN_24, 1.0f, 0.92f, 0.45f);
    drawCenteredText2D(cx, cy + 5.0f,  "Press [P] or [ENTER] to Resume", GLUT_BITMAP_HELVETICA_18, 0.92f, 0.96f, 1.0f);
    drawCenteredText2D(cx, cy - 30.0f, "Press [R] to Restart  |  [X] Reset Camera", GLUT_BITMAP_HELVETICA_12, 0.68f, 0.88f, 1.0f);
    drawCenteredText2D(cx, cy - 58.0f, "Press [Q] to Quit", GLUT_BITMAP_HELVETICA_12, 0.85f, 0.72f, 0.72f);
}

static void drawEndOverlay(bool won) {
    float W = (float)gGame.windowWidth;
    float H = (float)gGame.windowHeight;
    float cx = W * 0.5f;
    float cy = H * 0.5f;
    char buf[128];

    drawRect2D(0, 0, W, H, 0.0f, 0.02f, 0.08f, 0.62f);
    drawTexturedRect2D(cx - 260.0f, cy - 155.0f, 520.0f, 310.0f, TEX_HUD_BANNER, 0.95f);

    if (won) {
        drawCenteredText2D(cx, cy + 104.0f, "NEIGHBORHOOD CLEARED! YOU WIN!", GLUT_BITMAP_TIMES_ROMAN_24, 0.42f, 1.0f, 0.62f);
    } else {
        const char* reason = (gGame.lives <= 0) ? "OUT OF HEARTS!" : "TIME'S UP!";
        sprintf(buf, "GAME OVER - %s", reason);
        drawCenteredText2D(cx, cy + 104.0f, buf, GLUT_BITMAP_TIMES_ROMAN_24, 1.0f, 0.36f, 0.36f);
    }

    sprintf(buf, "FINAL SCORE: %d   (BEST: %d)", gGame.score, gGame.highScore);
    drawCenteredText2D(cx, cy + 52.0f, buf, GLUT_BITMAP_HELVETICA_18, 1.0f, 0.94f, 0.48f);

    sprintf(buf, "Day Cubes: %d / %d   |   Hidden Night Phantom Cubes: %d / %d",
            gGame.collectedDayCubes, gGame.totalDayCubes,
            gGame.collectedNightCubes, gGame.totalNightCubes);
    drawCenteredText2D(cx, cy + 14.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.86f, 0.94f, 1.0f);

    if (won) {
        const char* rank = (gGame.score >= 5200) ? "RANK S - MASTER SKATER!" :
                           (gGame.score >= 4200) ? "RANK A - NIGHT SEEKER!" :
                           (gGame.score >= 3200) ? "RANK B - STREET PRO!" : "RANK C - CLEAR!";
        drawCenteredText2D(cx, cy - 28.0f, rank, GLUT_BITMAP_HELVETICA_18, 0.45f, 0.96f, 1.0f);
    } else {
        drawCenteredText2D(cx, cy - 28.0f, "Tip: Use [SPACE] to jump red hazards & [N]+[F] for hidden cubes!",
                           GLUT_BITMAP_HELVETICA_12, 0.78f, 0.88f, 0.96f);
    }

    drawCenteredText2D(cx, cy - 88.0f, "Press [R] or [ENTER] to Play Again", GLUT_BITMAP_HELVETICA_18, 0.55f, 1.0f, 0.70f);
    drawCenteredText2D(cx, cy - 120.0f, "Press [Q] to Quit", GLUT_BITMAP_HELVETICA_12, 0.85f, 0.80f, 0.80f);
}

// ============================================================================
// Master HUD Dispatch
// ============================================================================
void drawHUD() {
    begin2D();

    if (gGame.state == STATE_MENU) {
        drawMenuOverlay();
    } else if (gGame.state == STATE_PLAYING) {
        drawGameplayHUD();
    } else if (gGame.state == STATE_PAUSED) {
        drawGameplayHUD();
        drawPauseOverlay();
    } else if (gGame.state == STATE_WIN) {
        drawGameplayHUD();
        drawEndOverlay(true);
    } else if (gGame.state == STATE_GAMEOVER) {
        drawGameplayHUD();
        drawEndOverlay(false);
    }

    end2D();
}
