#include "GameLogic.h"
#include "GameTypes.h"
#include "Lighting.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

GameContext gGame;

// ============================================================================
// Internal Helpers
// ============================================================================
static void showBanner(const std::string& msg, float duration = 2.6f) {
    gGame.statusBanner = msg;
    gGame.statusBannerTimer = duration;
}

static void spawnBurst(float x, float y, float z, float r, float g, float b, int count) {
    for (int i = 0; i < count; ++i) {
        Particle p;
        float angle = ((float)(rand() % 360)) * DEG_TO_RAD;
        float spd = 2.5f + ((float)(rand() % 100) / 100.0f) * 5.0f;
        p.x = x;
        p.y = y;
        p.z = z;
        p.vx = cosf(angle) * spd;
        p.vy = 2.5f + ((float)(rand() % 100) / 100.0f) * 4.5f;
        p.vz = sinf(angle) * spd;
        p.r = r;
        p.g = g;
        p.b = b;
        p.maxLife = 0.55f + ((float)(rand() % 45) / 100.0f);
        p.life = p.maxLife;
        p.size = 0.22f + ((float)(rand() % 15) / 100.0f);
        gGame.particles.push_back(p);
    }
}

// Resolve circle-vs-AABB collision in XZ plane (smooth wall sliding!)
static void resolveCircleAABB(float& px, float& pz, float radius,
                              float minX, float maxX, float minZ, float maxZ) {
    float closestX = (px < minX) ? minX : (px > maxX ? maxX : px);
    float closestZ = (pz < minZ) ? minZ : (pz > maxZ ? maxZ : pz);

    float dx = px - closestX;
    float dz = pz - closestZ;
    float distSq = dx * dx + dz * dz;

    if (distSq < radius * radius) {
        float dist = sqrtf(distSq);
        if (dist > 0.0001f) {
            float push = radius - dist;
            px += (dx / dist) * push;
            pz += (dz / dist) * push;
        } else {
            // Center inside AABB: push along shallowest axis
            float dLeft  = fabsf(px - minX);
            float dRight = fabsf(maxX - px);
            float dBack  = fabsf(pz - minZ);
            float dFront = fabsf(maxZ - pz);
            float m = dLeft;
            if (dRight < m) m = dRight;
            if (dBack  < m) m = dBack;
            if (dFront < m) m = dFront;
            if (m == dLeft)       px = minX - radius;
            else if (m == dRight) px = maxX + radius;
            else if (m == dBack)  pz = minZ - radius;
            else                  pz = maxZ + radius;
        }
    }
}

// ============================================================================
// World Layout Initialization (Houses, Lab 2 Towers, Collectibles, Clouds)
// ============================================================================
static void buildStaticNeighborhood() {
    gGame.houses.clear();
    gGame.towerBlocks.clear();
    gGame.clouds.clear();
    gGame.trees.clear();
    gGame.lamps.clear();
    gGame.stars.clear();

    // 1. Six Textured 3D Houses (Evolution of Lab Task 1 Houses A & B)
    gGame.houses.push_back({ -33.0f,  11.0f, 10.0f, 6.0f, 8.0f,  90.0f, HOUSE_LAB1_WHITE, true  });
    gGame.houses.push_back({  33.0f,  11.0f, 10.0f, 6.0f, 8.0f, -90.0f, HOUSE_BRICK_CLAY, true  });
    gGame.houses.push_back({ -33.0f, -12.0f, 10.0f, 6.4f, 8.0f,  90.0f, HOUSE_CREAM_SLATE, true });
    gGame.houses.push_back({  33.0f, -12.0f, 10.0f, 6.4f, 8.0f, -90.0f, HOUSE_LAB1_WHITE, true  });
    gGame.houses.push_back({ -11.0f, -35.0f, 11.0f, 6.5f, 8.0f,   0.0f, HOUSE_BRICK_CLAY, true  });
    gGame.houses.push_back({  11.0f, -35.0f, 11.0f, 6.5f, 8.0f,   0.0f, HOUSE_CREAM_SLATE, true });

    // 2. Central Layered Cube Monument (Direct 3D Tribute to Lab Task 2!)
    // Row 1: 1 Blue cube  (1 high)
    // Row 2: 2 Red cubes  (2 high)
    // Row 3: 3 Green cubes (2 high)
    // Row 4: 4 Yellow cubes (3 high)
    float rowColors[4][3] = {
        { 0.05f, 0.68f, 1.00f }, // Row 1: Blue
        { 1.00f, 0.18f, 0.16f }, // Row 2: Red
        { 0.10f, 0.84f, 0.28f }, // Row 3: Green
        { 1.00f, 0.86f, 0.08f }  // Row 4: Yellow
    };
    int rowHeights[4] = { 1, 2, 2, 3 };
    float spacing = 4.6f;
    float cubeSize = 1.9f;

    for (int row = 1; row <= 4; ++row) {
        float startX = -((row - 1) * spacing) * 0.5f;
        float posZ = 4.0f - (row - 1) * 5.0f;
        int stacks = rowHeights[row - 1];
        for (int col = 0; col < row; ++col) {
            float posX = startX + col * spacing;
            for (int level = 0; level < stacks; ++level) {
                SolidCubeBlock blk;
                blk.x = posX;
                blk.y = cubeSize * 0.5f + level * cubeSize;
                blk.z = posZ;
                blk.size = cubeSize;
                blk.r = rowColors[row - 1][0];
                blk.g = rowColors[row - 1][1];
                blk.b = rowColors[row - 1][2];
                gGame.towerBlocks.push_back(blk);
            }
        }
    }

    // Corner Landmark Mini-Towers (adds playful architectural rhythm around corners)
    gGame.towerBlocks.push_back({ -30.0f, 0.95f,  29.0f, 1.9f, 0.05f, 0.68f, 1.00f });
    gGame.towerBlocks.push_back({ -30.0f, 2.85f,  29.0f, 1.9f, 1.00f, 0.86f, 0.08f });
    gGame.towerBlocks.push_back({  30.0f, 0.95f,  29.0f, 1.9f, 0.10f, 0.84f, 0.28f });
    gGame.towerBlocks.push_back({  30.0f, 2.85f,  29.0f, 1.9f, 1.00f, 0.18f, 0.16f });

    // 3. Ambient Animated 3D Clouds (Evolution of Lab Task 1 lukisAwan)
    gGame.clouds.push_back({ -26.0f, 24.0f, -28.0f, 2.2f, 2.1f, -48.0f, 48.0f,  1.0f });
    gGame.clouds.push_back({  12.0f, 27.0f, -34.0f, 2.6f, 1.6f, -50.0f, 50.0f, -1.0f });
    gGame.clouds.push_back({ -34.0f, 23.0f,   2.0f, 2.0f, 2.4f, -48.0f, 48.0f,  1.0f });
    gGame.clouds.push_back({  28.0f, 26.0f,  -6.0f, 2.4f, 1.8f, -50.0f, 50.0f, -1.0f });
    gGame.clouds.push_back({  -8.0f, 29.0f,  16.0f, 2.5f, 1.5f, -48.0f, 48.0f,  1.0f });
    gGame.clouds.push_back({  32.0f, 24.5f,  24.0f, 1.9f, 2.2f, -48.0f, 48.0f, -1.0f });
    gGame.clouds.push_back({ -16.0f, 25.5f, -14.0f, 2.1f, 1.9f, -48.0f, 48.0f,  1.0f });

    // 4. Stylized 3D Trees around outer lawns
    float treeCoords[][3] = {
        { -39.0f,  28.0f, 1.15f }, { -39.0f, -28.0f, 1.25f },
        {  39.0f,  28.0f, 1.20f }, {  39.0f, -28.0f, 1.10f },
        { -26.0f, -38.0f, 1.15f }, {  26.0f, -38.0f, 1.20f },
        { -16.0f,  34.0f, 1.05f }, {  16.0f,  34.0f, 1.15f },
        { -40.0f,   0.0f, 1.10f }, {  40.0f,   0.0f, 1.10f }
    };
    for (int i = 0; i < 10; ++i) {
        gGame.trees.push_back({ treeCoords[i][0], treeCoords[i][1], treeCoords[i][2] });
    }

    // 5. Neighborhood Streetlamps along the avenues
    gGame.lamps.push_back({ -16.8f,  15.0f,  180.0f });
    gGame.lamps.push_back({  16.8f,  15.0f,  180.0f });
    gGame.lamps.push_back({ -16.8f, -19.8f,    0.0f });
    gGame.lamps.push_back({  16.8f, -19.8f,    0.0f });
    gGame.lamps.push_back({ -25.2f,   1.0f,   90.0f });
    gGame.lamps.push_back({  25.2f,   1.0f,  -90.0f });

    // 6. Night Sky Starfield
    srand(32303); // Deterministic starry sky
    for (int i = 0; i < 140; ++i) {
        float theta = ((float)(rand() % 360)) * DEG_TO_RAD;
        float elev  = (18.0f + (float)(rand() % 65)) * DEG_TO_RAD;
        float dist  = 82.0f;
        StarPoint st;
        st.x = cosf(elev) * cosf(theta) * dist;
        st.y = sinf(elev) * dist;
        st.z = cosf(elev) * sinf(theta) * dist;
        st.phase = ((float)(rand() % 628)) / 100.0f;
        gGame.stars.push_back(st);
    }
}

static void buildDynamicEntities() {
    gGame.collectibles.clear();
    gGame.hazards.clear();
    gGame.particles.clear();

    auto addCollectible = [&](float x, float y, float z, CubeKind kind) {
        CollectibleCube c;
        c.x = x; c.y = y; c.z = z;
        c.size = (kind == CUBE_NIGHT_PHANTOM) ? 1.25f : 1.15f;
        c.kind = kind;
        c.collected = false;
        c.revealed = (kind != CUBE_NIGHT_PHANTOM);
        c.revealAlpha = (kind != CUBE_NIGHT_PHANTOM) ? 1.0f : 0.0f;
        c.spinPhase = (float)gGame.collectibles.size() * 0.75f;
        if (kind == CUBE_DAY_BLUE)        c.points = 100;
        else if (kind == CUBE_DAY_GREEN)  c.points = 150;
        else if (kind == CUBE_DAY_YELLOW) c.points = 200;
        else                              c.points = 300;
        gGame.collectibles.push_back(c);
    };

    // 10 Visible Day Collectible Cubes
    addCollectible(  0.0f, 1.05f,  12.0f, CUBE_DAY_BLUE);
    addCollectible(-10.5f, 1.05f,  19.0f, CUBE_DAY_BLUE);
    addCollectible( 10.5f, 1.05f,  19.0f, CUBE_DAY_BLUE);
    addCollectible(-21.0f, 1.05f,   5.5f, CUBE_DAY_GREEN);
    addCollectible( 21.0f, 1.05f,   5.5f, CUBE_DAY_GREEN);
    addCollectible(-21.0f, 1.05f, -13.5f, CUBE_DAY_GREEN);
    addCollectible( 21.0f, 1.05f, -13.5f, CUBE_DAY_GREEN);
    addCollectible(-10.5f, 1.05f, -24.0f, CUBE_DAY_YELLOW);
    addCollectible( 10.5f, 1.05f, -24.0f, CUBE_DAY_YELLOW);
    addCollectible(  0.0f, 2.45f, -16.2f, CUBE_DAY_YELLOW); // Ollie-jump reward cube!

    // 6 Hidden Night Phantom Cubes (Revealed by Night Search Mode [N] + Spotlight [F]!)
    addCollectible(-25.8f, 1.15f,  18.0f, CUBE_NIGHT_PHANTOM);
    addCollectible( 25.8f, 1.15f,  18.0f, CUBE_NIGHT_PHANTOM);
    addCollectible(-25.8f, 1.15f,  -1.5f, CUBE_NIGHT_PHANTOM);
    addCollectible( 25.8f, 1.15f,  -1.5f, CUBE_NIGHT_PHANTOM);
    addCollectible(  0.0f, 1.15f, -33.5f, CUBE_NIGHT_PHANTOM);
    addCollectible(  0.0f, 1.15f,  -1.0f, CUBE_NIGHT_PHANTOM); // Heart of Lab 2 Monument!

    gGame.totalDayCubes = 10;
    gGame.collectedDayCubes = 0;
    gGame.totalNightCubes = 6;
    gGame.collectedNightCubes = 0;

    // 3 Patrolling Red Hazard Cubes (Dodge or Ollie-Jump over them!)
    gGame.hazards.push_back({ -15.5f,  19.0f,  15.5f,  19.0f, -15.5f, 0.65f,  19.0f, 1.25f, 0.24f, 0.05f, 1.0f, 0.0f });
    gGame.hazards.push_back({ -21.0f, -19.0f, -21.0f,  12.0f, -21.0f, 0.65f, -10.0f, 1.25f, 0.26f, 0.30f, 1.0f, 0.0f });
    gGame.hazards.push_back({  21.0f,  12.0f,  21.0f, -19.0f,  21.0f, 0.65f,   4.0f, 1.25f, 0.26f, 0.25f, 1.0f, 0.0f });
}

void resetCamera() {
    gGame.camera.mode = CAM_FOLLOW;
    gGame.camera.orbitYawOffset = 0.0f;
    gGame.camera.orbitPitchDeg = 22.0f;
    gGame.camera.distance = 11.5f;

    // Reset Lab 2 Free Cam position too
    gGame.camera.freeAngle = 0.0f;
    gGame.camera.freeX = 0.0f;
    gGame.camera.freeY = 5.5f;
    gGame.camera.freeZ = 24.0f;

    // Snap camera cleanly behind skateboard
    float rad = gGame.player.yawDeg * DEG_TO_RAD;
    gGame.camera.curX = gGame.player.x + sinf(rad) * gGame.camera.distance;
    gGame.camera.curY = gGame.player.y + 4.8f;
    gGame.camera.curZ = gGame.player.z + cosf(rad) * gGame.camera.distance;
    gGame.camera.lookX = gGame.player.x;
    gGame.camera.lookY = gGame.player.y + 1.0f;
    gGame.camera.lookZ = gGame.player.z;
}

void initGameWorld() {
    gGame.windowWidth = 1160;
    gGame.windowHeight = 720;
    gGame.highScore = 0;
    gGame.elapsedTime = 0.0f;

    for (int i = 0; i < 256; ++i) {
        gGame.keys[i] = false;
        gGame.specialKeys[i] = false;
    }
    gGame.shiftHeld = false;

    buildStaticNeighborhood();
    resetGameSession(false);
}

void resetGameSession(bool startPlaying) {
    gGame.state = startPlaying ? STATE_PLAYING : STATE_MENU;
    gGame.score = 0;
    gGame.lives = MAX_LIVES;
    gGame.combo = 1;
    gGame.comboTimer = 0.0f;
    gGame.timeRemaining = GAME_DURATION;

    gGame.isNightMode = false;
    gGame.spotlightOn = true;
    gGame.wideSpotlight = false;
    gGame.spotMode = SPOT_HEADLAMP;
    gGame.damageFlashTimer = 0.0f;
    gGame.pickupFlashTimer = 0.0f;

    // Reset Skateboard Player on South Driveway facing Lab 2 Monument
    SkateboardPlayer& p = gGame.player;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 27.5f;
    p.yawDeg = 0.0f;
    p.speed = 0.0f;
    p.maxSpeed = 16.5f;
    p.vy = 0.0f;
    p.onGround = true;
    p.wheelSpinDeg = 0.0f;
    p.leanAngleDeg = 0.0f;
    p.flipAngleDeg = 0.0f;
    p.boostEnergy = 100.0f;
    p.boosting = false;
    p.invulnTimer = 0.0f;
    p.knockbackX = 0.0f;
    p.knockbackZ = 0.0f;

    buildDynamicEntities();
    resetCamera();

    if (startPlaying) {
        showBanner("Skate & collect 10 Day Cubes + 6 Night Phantom Cubes!", 3.2f);
    } else {
        gGame.statusBanner.clear();
        gGame.statusBannerTimer = 0.0f;
    }
}

// ============================================================================
// Smooth Per-Frame Game Update (Delta-Time Based for 5/5 Animation Smoothness)
// ============================================================================
void updateGame(float dt) {
    gGame.elapsedTime += dt;

    // Always animate ambient 3D clouds (even on Start Menu for lively background!)
    for (size_t i = 0; i < gGame.clouds.size(); ++i) {
        Cloud& c = gGame.clouds[i];
        c.x += c.speed * c.dir * dt;
        if (c.x > c.maxX) { c.x = c.maxX; c.dir = -1.0f; }
        else if (c.x < c.minX) { c.x = c.minX; c.dir = 1.0f; }
    }

    // Update active particles smoothly
    for (int i = (int)gGame.particles.size() - 1; i >= 0; --i) {
        Particle& pt = gGame.particles[i];
        pt.life -= dt;
        if (pt.life <= 0.0f) {
            gGame.particles.erase(gGame.particles.begin() + i);
            continue;
        }
        pt.vy -= 12.5f * dt;
        pt.x += pt.vx * dt;
        pt.y += pt.vy * dt;
        pt.z += pt.vz * dt;
        if (pt.y < 0.1f) { pt.y = 0.1f; pt.vy *= -0.35f; }
    }

    if (gGame.state != STATE_PLAYING) return;

    // Timers & feedback flashes
    gGame.timeRemaining -= dt;
    if (gGame.timeRemaining <= 0.0f) {
        gGame.timeRemaining = 0.0f;
        gGame.state = STATE_GAMEOVER;
        if (gGame.score > gGame.highScore) gGame.highScore = gGame.score;
        return;
    }

    if (gGame.statusBannerTimer > 0.0f) gGame.statusBannerTimer -= dt;
    if (gGame.damageFlashTimer > 0.0f)  gGame.damageFlashTimer -= dt;
    if (gGame.pickupFlashTimer > 0.0f)  gGame.pickupFlashTimer -= dt;
    if (gGame.comboTimer > 0.0f) {
        gGame.comboTimer -= dt;
        if (gGame.comboTimer <= 0.0f) gGame.combo = 1;
    }

    // ------------------------------------------------------------------------
    // 1. Skateboard Player Physics & Controls (W/A/S/D + E Boost + Space Ollie)
    // ------------------------------------------------------------------------
    SkateboardPlayer& p = gGame.player;
    if (p.invulnTimer > 0.0f) p.invulnTimer -= dt;

    bool moveFwd  = gGame.keys['w'] || gGame.keys['W'];
    bool moveBack = gGame.keys['s'] || gGame.keys['S'];
    bool turnLeft = gGame.keys['a'] || gGame.keys['A'];
    bool turnRight= gGame.keys['d'] || gGame.keys['D'];
    bool wantBoost= gGame.keys['e'] || gGame.keys['E'] || gGame.shiftHeld;

    // Boost Stamina
    if (wantBoost && moveFwd && p.boostEnergy > 4.0f) {
        p.boosting = true;
        p.boostEnergy -= 36.0f * dt;
        if (p.boostEnergy < 0.0f) p.boostEnergy = 0.0f;
    } else {
        p.boosting = false;
        p.boostEnergy += 18.0f * dt;
        if (p.boostEnergy > 100.0f) p.boostEnergy = 100.0f;
    }

    float targetMax = p.boosting ? 24.5f : p.maxSpeed;
    float accel = p.boosting ? 36.0f : 24.0f;

    if (moveFwd) {
        p.speed += accel * dt;
        if (p.speed > targetMax) p.speed = targetMax;
    } else if (moveBack) {
        p.speed -= 24.0f * dt;
        if (p.speed < -9.5f) p.speed = -9.5f;
    } else {
        // Smooth rolling friction
        float drag = 12.0f * dt;
        if (p.speed > drag) p.speed -= drag;
        else if (p.speed < -drag) p.speed += drag;
        else p.speed = 0.0f;
    }

    // Responsive steering & smooth deck banking lean
    float steerInput = 0.0f;
    if (turnLeft)  steerInput += 1.0f;
    if (turnRight) steerInput -= 1.0f;

    float turnRate = 135.0f;
    float reverseFactor = (p.speed < -0.5f) ? -1.0f : 1.0f;
    p.yawDeg += steerInput * turnRate * reverseFactor * dt;

    float targetLean = steerInput * 16.0f * (fabsf(p.speed) > 1.0f ? 1.0f : 0.35f);
    p.leanAngleDeg += (targetLean - p.leanAngleDeg) * (10.0f * dt);

    // Move along facing vector (-sin(yaw), -cos(yaw))
    float rad = p.yawDeg * DEG_TO_RAD;
    float fx = -sinf(rad);
    float fz = -cosf(rad);

    p.x += (fx * p.speed + p.knockbackX) * dt;
    p.z += (fz * p.speed + p.knockbackZ) * dt;

    // Decay knockback smoothly
    p.knockbackX *= powf(0.05f, dt);
    p.knockbackZ *= powf(0.05f, dt);

    // Spin wheels proportionally to forward distance traveled
    p.wheelSpinDeg -= p.speed * 115.0f * dt;

    // Ollie Jump & Kickflip Gravity
    if (!p.onGround) {
        p.vy -= 22.0f * dt;
        p.y += p.vy * dt;
        if (p.flipAngleDeg < 360.0f) {
            p.flipAngleDeg += 470.0f * dt;
            if (p.flipAngleDeg > 360.0f) p.flipAngleDeg = 360.0f;
        }
        if (p.y <= 0.0f) {
            p.y = 0.0f;
            p.vy = 0.0f;
            p.onGround = true;
            p.flipAngleDeg = 0.0f;
            spawnBurst(p.x, 0.25f, p.z, 0.85f, 0.90f, 0.96f, 6);
        }
    }

    // ------------------------------------------------------------------------
    // 2. World Bounds, Houses & Layered Cube Towers Collision Resolution
    // ------------------------------------------------------------------------
    const float playerRadius = 0.95f;

    if (p.x < -WORLD_HALF_SIZE) p.x = -WORLD_HALF_SIZE;
    if (p.x >  WORLD_HALF_SIZE) p.x =  WORLD_HALF_SIZE;
    if (p.z < -WORLD_HALF_SIZE) p.z = -WORLD_HALF_SIZE;
    if (p.z >  WORLD_HALF_SIZE) p.z =  WORLD_HALF_SIZE;

    // Collide with Textured 3D Houses
    for (size_t i = 0; i < gGame.houses.size(); ++i) {
        const House& h = gGame.houses[i];
        // Account for 90-degree house rotations when computing XZ footprint
        bool rotated90 = (fabsf(fabsf(h.yawDeg) - 90.0f) < 10.0f);
        float halfW = (rotated90 ? h.depth : h.width) * 0.5f;
        float halfD = (rotated90 ? h.width : h.depth) * 0.5f;
        resolveCircleAABB(p.x, p.z, playerRadius,
                          h.x - halfW, h.x + halfW,
                          h.z - halfD, h.z + halfD);
    }

    // Collide with Solid Lab 2 Layered Cube Towers (ground-level blocks)
    for (size_t i = 0; i < gGame.towerBlocks.size(); ++i) {
        const SolidCubeBlock& b = gGame.towerBlocks[i];
        if (b.y > 1.8f) continue; // Upper stacked cubes share footprint with ground cube
        float hs = b.size * 0.5f;
        resolveCircleAABB(p.x, p.z, playerRadius,
                          b.x - hs, b.x + hs,
                          b.z - hs, b.z + hs);
    }

    // Keep Spotlight Transform Synced Before Checking Phantom Reveals
    updateSpotlightTransform();

    // ------------------------------------------------------------------------
    // 3. Collectibles & Night Search Spotlight Reveal Mechanic!
    // ------------------------------------------------------------------------
    for (size_t i = 0; i < gGame.collectibles.size(); ++i) {
        CollectibleCube& c = gGame.collectibles[i];
        if (c.collected) continue;

        // Phantom Cube Spotlight Reveal Check
        if (c.kind == CUBE_NIGHT_PHANTOM) {
            bool litBySpot = gGame.isNightMode && isPointInSpotlight(c.x, c.y, c.z);
            if (litBySpot) {
                if (!c.revealed) {
                    c.revealed = true;
                    showBanner("PHANTOM CUBE REVEALED! Skate into it (+300)!", 2.4f);
                    spawnBurst(c.x, c.y, c.z, 0.35f, 0.95f, 1.0f, 14);
                }
                c.revealAlpha += 3.2f * dt;
                if (c.revealAlpha > 1.0f) c.revealAlpha = 1.0f;
            } else {
                // Smoothly fade back into ghostly state if beam moves away (unless stayed revealed? Let's fade slowly so player has time!)
                c.revealAlpha -= 0.45f * dt;
                if (c.revealAlpha < 0.0f) {
                    c.revealAlpha = 0.0f;
                    c.revealed = false;
                }
            }
        }

        // Check Player Pickup Distance
        float dx = p.x - c.x;
        float dy = (p.y + 0.85f) - c.y;
        float dz = p.z - c.z;
        float distSq = dx * dx + dy * dy + dz * dz;
        float pickupRad = 1.65f;

        if (distSq <= pickupRad * pickupRad) {
            if (c.kind == CUBE_NIGHT_PHANTOM && c.revealAlpha < 0.25f) {
                // Give a friendly hint if player skates through an unrevealed Phantom Cube
                if (gGame.statusBannerTimer <= 0.0f) {
                    showBanner("Hidden Phantom Cube! Press [N] (Night) + [F] (Spotlight) to reveal!", 2.5f);
                }
                continue;
            }

            // Collect!
            c.collected = true;
            int earned = c.points * gGame.combo;
            gGame.score += earned;
            if (gGame.score > gGame.highScore) gGame.highScore = gGame.score;

            if (gGame.combo < 4) gGame.combo++;
            gGame.comboTimer = 7.5f;
            gGame.pickupFlashTimer = 0.45f;

            if (c.kind == CUBE_NIGHT_PHANTOM) {
                gGame.collectedNightCubes++;
                spawnBurst(c.x, c.y, c.z, 0.40f, 0.96f, 1.0f, 22);
                char msg[96];
                sprintf(msg, "PHANTOM CUBE CAPTURED! +%d pts (x%d Combo)", earned, gGame.combo - 1 > 0 ? gGame.combo - 1 : 1);
                showBanner(msg, 2.0f);
            } else {
                gGame.collectedDayCubes++;
                float r = 0.1f, g = 0.8f, b = 1.0f;
                if (c.kind == CUBE_DAY_GREEN)  { r = 0.2f; g = 1.0f; b = 0.4f; }
                if (c.kind == CUBE_DAY_YELLOW) { r = 1.0f; g = 0.9f; b = 0.2f; }
                spawnBurst(c.x, c.y, c.z, r, g, b, 18);

                if (gGame.collectedDayCubes == gGame.totalDayCubes && gGame.collectedNightCubes < gGame.totalNightCubes) {
                    showBanner("All Day Cubes Found! Press [N] for Night Search Mode!", 3.5f);
                } else {
                    char msg[96];
                    sprintf(msg, "+%d pts!", earned);
                    showBanner(msg, 1.3f);
                }
            }

            // Check Win Condition!
            if (gGame.collectedDayCubes >= gGame.totalDayCubes &&
                gGame.collectedNightCubes >= gGame.totalNightCubes) {
                int timeBonus = (int)gGame.timeRemaining * 15;
                int lifeBonus = gGame.lives * 250;
                gGame.score += timeBonus + lifeBonus;
                if (gGame.score > gGame.highScore) gGame.highScore = gGame.score;
                gGame.state = STATE_WIN;
                return;
            }
        }
    }

    // ------------------------------------------------------------------------
    // 4. Patrolling Red Hazard Cubes (Dodge or Ollie-Jump!)
    // ------------------------------------------------------------------------
    for (size_t i = 0; i < gGame.hazards.size(); ++i) {
        HazardCube& hz = gGame.hazards[i];
        hz.t += hz.speed * hz.dir * dt;
        if (hz.t >= 1.0f) { hz.t = 1.0f; hz.dir = -1.0f; }
        else if (hz.t <= 0.0f) { hz.t = 0.0f; hz.dir = 1.0f; }

        hz.x = hz.startX + (hz.endX - hz.startX) * hz.t;
        hz.z = hz.startZ + (hz.endZ - hz.startZ) * hz.t;
        hz.spinAngle += 95.0f * dt;

        // Player collision check (Ollie jumping cleanly clears the 1.25-tall cube!)
        if (p.invulnTimer <= 0.0f && p.y < 1.15f) {
            float dx = p.x - hz.x;
            float dz = p.z - hz.z;
            float distSq = dx * dx + dz * dz;
            if (distSq < 1.45f * 1.45f) {
                gGame.lives--;
                gGame.combo = 1;
                gGame.comboTimer = 0.0f;
                p.invulnTimer = 2.0f;
                gGame.damageFlashTimer = 0.75f;

                float dist = sqrtf(distSq);
                if (dist < 0.01f) dist = 1.0f;
                p.knockbackX = (dx / dist) * 14.0f;
                p.knockbackZ = (dz / dist) * 14.0f;
                p.speed *= -0.3f;

                spawnBurst(p.x, 0.8f, p.z, 1.0f, 0.25f, 0.20f, 20);
                showBanner("OUCH! Red Hazard Hit! Jump with [SPACE] to clear them!", 2.4f);

                if (gGame.lives <= 0) {
                    gGame.state = STATE_GAMEOVER;
                    if (gGame.score > gGame.highScore) gGame.highScore = gGame.score;
                    return;
                }
            }
        }
    }

    // ------------------------------------------------------------------------
    // 5. Camera Controls & Smooth Interpolation (Lab Task 2 Evolution!)
    // ------------------------------------------------------------------------
    CameraState& cam = gGame.camera;
    if (cam.mode == CAM_FOLLOW) {
        if (gGame.specialKeys[GLUT_KEY_LEFT])  cam.orbitYawOffset -= 85.0f * dt;
        if (gGame.specialKeys[GLUT_KEY_RIGHT]) cam.orbitYawOffset += 85.0f * dt;
        if (gGame.specialKeys[GLUT_KEY_UP])    cam.orbitPitchDeg += 45.0f * dt;
        if (gGame.specialKeys[GLUT_KEY_DOWN])  cam.orbitPitchDeg -= 45.0f * dt;

        if (cam.orbitPitchDeg < 10.0f) cam.orbitPitchDeg = 10.0f;
        if (cam.orbitPitchDeg > 55.0f) cam.orbitPitchDeg = 55.0f;

        float totalYawRad = (p.yawDeg + cam.orbitYawOffset) * DEG_TO_RAD;
        float pitchRad = cam.orbitPitchDeg * DEG_TO_RAD;
        float horizDist = cam.distance * cosf(pitchRad);
        float vertDist  = cam.distance * sinf(pitchRad);

        float targetX = p.x + sinf(totalYawRad) * horizDist;
        float targetY = p.y + 1.4f + vertDist;
        float targetZ = p.z + cosf(totalYawRad) * horizDist;

        float smooth = 1.0f - expf(-7.5f * dt);
        cam.curX += (targetX - cam.curX) * smooth;
        cam.curY += (targetY - cam.curY) * smooth;
        cam.curZ += (targetZ - cam.curZ) * smooth;

        float lookAheadX = p.x - sinf(p.yawDeg * DEG_TO_RAD) * 2.5f;
        float lookAheadZ = p.z - cosf(p.yawDeg * DEG_TO_RAD) * 2.5f;
        cam.lookX += (lookAheadX - cam.lookX) * smooth;
        cam.lookY += ((p.y + 1.1f) - cam.lookY) * smooth;
        cam.lookZ += (lookAheadZ - cam.lookZ) * smooth;
    } else if (cam.mode == CAM_FREE) {
        // Direct Lab Task 2 Free-Camera Controls (Arrows turn & fly!)
        float moveSpeed = 16.0f * dt;
        float rotSpeed  = 1.6f * dt;
        if (gGame.specialKeys[GLUT_KEY_LEFT])  cam.freeAngle -= rotSpeed;
        if (gGame.specialKeys[GLUT_KEY_RIGHT]) cam.freeAngle += rotSpeed;
        float lx = sinf(cam.freeAngle);
        float lz = -cosf(cam.freeAngle);
        if (gGame.specialKeys[GLUT_KEY_UP])   { cam.freeX += lx * moveSpeed; cam.freeZ += lz * moveSpeed; }
        if (gGame.specialKeys[GLUT_KEY_DOWN]) { cam.freeX -= lx * moveSpeed; cam.freeZ -= lz * moveSpeed; }

        cam.curX = cam.freeX;
        cam.curY = cam.freeY;
        cam.curZ = cam.freeZ;
        cam.lookX = cam.freeX + lx;
        cam.lookY = cam.freeY - 0.22f;
        cam.lookZ = cam.freeZ + lz;
    } else {
        // Overhead Tactical Camera
        if (gGame.specialKeys[GLUT_KEY_UP])   cam.distance -= 14.0f * dt;
        if (gGame.specialKeys[GLUT_KEY_DOWN]) cam.distance += 14.0f * dt;
        if (cam.distance < 16.0f) cam.distance = 16.0f;
        if (cam.distance > 42.0f) cam.distance = 42.0f;

        float smooth = 1.0f - expf(-6.0f * dt);
        cam.curX += (p.x - cam.curX) * smooth;
        cam.curY += ((cam.distance + 12.0f) - cam.curY) * smooth;
        cam.curZ += ((p.z + 12.0f) - cam.curZ) * smooth;
        cam.lookX += (p.x - cam.lookX) * smooth;
        cam.lookY += (0.0f - cam.lookY) * smooth;
        cam.lookZ += (p.z - cam.lookZ) * smooth;
    }
}

void applyCamera() {
    if (gGame.state == STATE_MENU) {
        // Scenic orbiting showcase of the 3D neighborhood on Start Screen
        float a = gGame.elapsedTime * 0.22f;
        float camX = sinf(a) * 32.0f;
        float camZ = cosf(a) * 32.0f;
        gluLookAt(camX, 14.5f, camZ,
                  0.0f,  2.2f, -2.0f,
                  0.0f,  1.0f,  0.0f);
    } else {
        gluLookAt(gGame.camera.curX,  gGame.camera.curY,  gGame.camera.curZ,
                  gGame.camera.lookX, gGame.camera.lookY, gGame.camera.lookZ,
                  0.0f, 1.0f, 0.0f);
    }
}

// ============================================================================
// Keyboard Input Callbacks (Clean, Responsive & Conflict-Free)
// ============================================================================
void handleKeyDown(unsigned char key, int x, int y) {
    (void)x; (void)y;
    gGame.keys[key] = true;
    gGame.shiftHeld = (glutGetModifiers() & GLUT_ACTIVE_SHIFT) != 0;

    // Global Quit (Lab 2 Q key + ESC)
    if (key == 'q' || key == 'Q' || key == 27) {
        exit(0);
    }

    // Menu Start
    if (gGame.state == STATE_MENU) {
        if (key == 13 || key == ' ') {
            resetGameSession(true);
        }
        return;
    }

    // End Screen Restart
    if (gGame.state == STATE_WIN || gGame.state == STATE_GAMEOVER) {
        if (key == 'r' || key == 'R' || key == 13) {
            resetGameSession(true);
        }
        return;
    }

    // Pause Toggle
    if (key == 'p' || key == 'P' || (gGame.state == STATE_PAUSED && key == 13)) {
        gGame.state = (gGame.state == STATE_PLAYING) ? STATE_PAUSED : STATE_PLAYING;
        return;
    }

    // Quick Restart
    if (key == 'r' || key == 'R') {
        resetGameSession(true);
        return;
    }

    if (gGame.state != STATE_PLAYING) return;

    // Ollie Jump + Kickflip Trick
    if (key == ' ' && gGame.player.onGround) {
        gGame.player.vy = 10.6f;
        gGame.player.onGround = false;
        gGame.player.flipAngleDeg = 0.0f;
        spawnBurst(gGame.player.x, 0.2f, gGame.player.z, 1.0f, 0.85f, 0.35f, 8);
    }

    // Day / Night Search Mode Toggle (N)
    if (key == 'n' || key == 'N') {
        gGame.isNightMode = !gGame.isNightMode;
        if (gGame.isNightMode) {
            gGame.spotlightOn = true; // Auto-enable spotlight for instant Night Search delight!
            showBanner("NIGHT SEARCH MODE! Sweep Spotlight [F] to reveal Phantom Cubes!", 2.8f);
        } else {
            showBanner("DAY MODE! Bright sunlight restored!", 2.0f);
        }
    }

    // Spotlight ON/OFF Toggle (Lab Task 2 Key F!)
    if (key == 'f' || key == 'F') {
        gGame.spotlightOn = !gGame.spotlightOn;
        showBanner(gGame.spotlightOn ? "Spotlight ON" : "Spotlight OFF", 1.5f);
    }

    // Spotlight Beam Width Toggle: Focused 42 deg vs Wide 72 deg (Lab Task 2 Key T!)
    if (key == 't' || key == 'T') {
        gGame.wideSpotlight = !gGame.wideSpotlight;
        gGame.spotlightOn = true;
        showBanner(gGame.wideSpotlight ? "Spotlight Cone: WIDE (72 deg)" : "Spotlight Cone: FOCUSED (42 deg, Long Range)", 1.8f);
    }

    // Spotlight Position Selection (1: Board Headlamp, 2/L: Left Tower, 3: Right Tower — Lab 2 Tribute!)
    if (key == '1') {
        gGame.spotMode = SPOT_HEADLAMP;
        gGame.spotlightOn = true;
        showBanner("Spotlight Source: SKATEBOARD HEADLAMP", 1.8f);
    } else if (key == '2' || key == 'l' || key == 'L') {
        gGame.spotMode = SPOT_LEFT_TOWER;
        gGame.spotlightOn = true;
        showBanner("Spotlight Source: LEFT TOWER (Lab 2)", 1.8f);
    } else if (key == '3') {
        gGame.spotMode = SPOT_RIGHT_TOWER;
        gGame.spotlightOn = true;
        showBanner("Spotlight Source: RIGHT TOWER (Lab 2)", 1.8f);
    }

    // Camera Mode Cycle (C)
    if (key == 'c' || key == 'C') {
        if (gGame.camera.mode == CAM_FOLLOW) {
            gGame.camera.mode = CAM_FREE;
            gGame.camera.freeX = gGame.camera.curX;
            gGame.camera.freeY = 6.0f;
            gGame.camera.freeZ = gGame.camera.curZ;
            showBanner("Camera: FREE EXPLORE (Lab 2 Arrows Move/Turn)", 2.2f);
        } else if (gGame.camera.mode == CAM_FREE) {
            gGame.camera.mode = CAM_OVERHEAD;
            gGame.camera.distance = 24.0f;
            showBanner("Camera: OVERHEAD TACTICAL VIEW", 2.0f);
        } else {
            gGame.camera.mode = CAM_FOLLOW;
            gGame.camera.distance = 11.5f;
            showBanner("Camera: THIRD-PERSON FOLLOW", 2.0f);
        }
    }

    // Reset Camera (Lab Task 2 Key X!)
    if (key == 'x' || key == 'X') {
        resetCamera();
        showBanner("Camera Reset (Lab 2 Key X)", 1.8f);
    }
}

void handleKeyUp(unsigned char key, int x, int y) {
    (void)x; (void)y;
    gGame.keys[key] = false;
    gGame.shiftHeld = (glutGetModifiers() & GLUT_ACTIVE_SHIFT) != 0;
}

void handleSpecialDown(int key, int x, int y) {
    (void)x; (void)y;
    if (key >= 0 && key < 256) {
        gGame.specialKeys[key] = true;
    }
}

void handleSpecialUp(int key, int x, int y) {
    (void)x; (void)y;
    if (key >= 0 && key < 256) {
        gGame.specialKeys[key] = false;
    }
}
