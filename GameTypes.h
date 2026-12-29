#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <vector>
#include <string>

// ============================================================================
// Constants & Mathematical Helpers
// ============================================================================
const float PI_F = 3.14159265f;
const float DEG_TO_RAD = PI_F / 180.0f;

const float WORLD_HALF_SIZE = 44.0f;   // Playable neighborhood bounds [-44, 44]
const float GAME_DURATION   = 180.0f;  // 3 minutes countdown
const int   MAX_LIVES       = 3;

// ============================================================================
// Enumerations
// ============================================================================
enum GameState {
    STATE_MENU = 0,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_WIN,
    STATE_GAMEOVER
};

enum CameraMode {
    CAM_FOLLOW = 0,     // Smooth third-person follow behind skateboard
    CAM_FREE,           // Lab Task 2 style free camera (Arrow keys move/turn)
    CAM_OVERHEAD        // Elevated tactical overview
};

enum SpotlightMode {
    SPOT_HEADLAMP = 0,  // Mounted on player skateboard (follows player aim)
    SPOT_LEFT_TOWER,    // Lab Task 2 tribute: elevated left spotlight
    SPOT_RIGHT_TOWER    // Lab Task 2 tribute: elevated right spotlight
};

enum CubeKind {
    CUBE_DAY_BLUE = 0,      // +100 pts (Lab 2 Row 1 color)
    CUBE_DAY_GREEN,         // +150 pts (Lab 2 Row 3 color)
    CUBE_DAY_YELLOW,        // +200 pts (Lab 2 Row 4 color)
    CUBE_NIGHT_PHANTOM      // +300 pts (Hidden; revealed by Night Spotlight!)
};

enum HouseStyle {
    HOUSE_LAB1_WHITE = 0,   // Tribute to Lab 1 House B (white wall, black roof, red door, blue windows)
    HOUSE_BRICK_CLAY,       // Warm brick wall, clay roof (evolution of Lab 1 House A)
    HOUSE_CREAM_SLATE       // Cream stucco wall, slate roof
};

// ============================================================================
// World Entity Structures
// ============================================================================
struct House {
    float x, z;             // Center position on ground (y = 0)
    float width, height, depth;
    float yawDeg;           // Orientation (0 = front faces +Z, 90 = +X, 180 = -Z, 270 = -X)
    HouseStyle style;
    bool hasPorch;
};

struct SolidCubeBlock {
    float x, y, z;          // Center position
    float size;             // Cube side length
    float r, g, b;          // Lab 2 row color tint
};

struct CollectibleCube {
    float x, y, z;          // Base position
    float size;
    CubeKind kind;
    bool collected;
    bool revealed;          // True when illuminated by spotlight (for phantom cubes)
    float revealAlpha;      // Smooth fade-in [0..1] when revealed
    float spinPhase;
    int points;
};

struct HazardCube {
    float startX, startZ;
    float endX, endZ;
    float x, y, z;
    float size;
    float speed;
    float t;                // Interpolation parameter [0..1]
    float dir;              // +1 or -1
    float spinAngle;
};

struct Cloud {
    float x, y, z;
    float scale;
    float speed;
    float minX, maxX;
    float dir;              // Bouncing direction like Lab 1 lukisAwan()
};

struct Tree {
    float x, z;
    float scale;
};

struct StreetLamp {
    float x, z;
    float yawDeg;
};

struct Particle {
    float x, y, z;
    float vx, vy, vz;
    float r, g, b;
    float life;
    float maxLife;
    float size;
};

struct StarPoint {
    float x, y, z;
    float phase;
};

// ============================================================================
// Player Skateboard State (Evolution of Lab Task 1 Skateboard)
// ============================================================================
struct SkateboardPlayer {
    float x, y, z;
    float yawDeg;           // Facing direction in degrees (0 = -Z forward)
    float speed;
    float maxSpeed;
    float vy;               // Vertical velocity for Ollie jump
    bool  onGround;
    float wheelSpinDeg;     // Spinning wheel animation
    float leanAngleDeg;     // Smooth bank/tilt when turning
    float flipAngleDeg;     // Kickflip trick spin during Ollie
    float boostEnergy;      // [0..100]
    bool  boosting;
    float invulnTimer;      // Brief invulnerability after hazard hit
    float knockbackX, knockbackZ;
};

// ============================================================================
// Camera State (Evolution of Lab Task 2 Camera + Reset Key)
// ============================================================================
struct CameraState {
    CameraMode mode;
    // Follow cam orbit offsets
    float orbitYawOffset;
    float orbitPitchDeg;
    float distance;
    // Smooth interpolated camera position
    float curX, curY, curZ;
    float lookX, lookY, lookZ;
    // Free cam (Lab 2 style)
    float freeX, freeY, freeZ;
    float freeAngle;        // Radians, like Lab 2 angle
};

// ============================================================================
// Global Game State Container
// ============================================================================
struct GameContext {
    GameState state;
    int windowWidth;
    int windowHeight;

    // Gameplay metrics
    int score;
    int highScore;
    int lives;
    int combo;
    float comboTimer;
    float timeRemaining;
    float elapsedTime;

    int totalDayCubes;
    int collectedDayCubes;
    int totalNightCubes;
    int collectedNightCubes;

    // Day/Night & Spotlight Mechanic (Lab 2 evolution)
    bool isNightMode;
    bool spotlightOn;
    bool wideSpotlight;         // false = 45 deg focused, true = 80 deg wide
    SpotlightMode spotMode;
    float spotPos[4];           // Current world spotlight position
    float spotDir[3];           // Current normalized spotlight direction
    float spotCutoffDeg;        // Current spotlight cone half-angle

    // Feedback banners & visual effects
    std::string statusBanner;
    float statusBannerTimer;
    float damageFlashTimer;
    float pickupFlashTimer;

    // Input state arrays for smooth continuous control
    bool keys[256];
    bool specialKeys[256];
    bool shiftHeld;

    // Entities
    SkateboardPlayer player;
    CameraState camera;
    std::vector<House> houses;
    std::vector<SolidCubeBlock> towerBlocks;
    std::vector<CollectibleCube> collectibles;
    std::vector<HazardCube> hazards;
    std::vector<Cloud> clouds;
    std::vector<Tree> trees;
    std::vector<StreetLamp> lamps;
    std::vector<Particle> particles;
    std::vector<StarPoint> stars;
};

extern GameContext gGame;

#endif // GAME_TYPES_H
