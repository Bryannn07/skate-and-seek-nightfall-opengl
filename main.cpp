// ============================================================================
// SKATE & SEEK: NIGHTFALL - 3D OpenGL Game Project (IM32303)
// Built on Lab Task 1 (Houses, Skateboard, Animated Clouds)
//      and Lab Task 2 (Layered Cube Towers, Camera + Reset Key, Spotlights)
// ============================================================================
#include <windows.h>
#include <GL/glut.h>

#include "GameTypes.h"
#include "Textures.h"
#include "Lighting.h"
#include "WorldObjects.h"
#include "GameLogic.h"
#include "HUD.h"
#include "Clouds.h"
#include "Skater.h"          // <-- NEW: watak skater

static int gLastTimeMs = 0;

static void reshape(int w, int h) {
    if (h <= 0) h = 1;
    gGame.windowWidth = w;
    gGame.windowHeight = h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50.0, (double)w / (double)h, 0.25, 220.0);
    glMatrixMode(GL_MODELVIEW);
}

static void display() {
    applyLightingAndSky();

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // 1. Setup 3D Camera (Follow / Free Lab 2 / Overhead)
    applyCamera();

    // 2. Re-apply world-space lights after camera view transform!
    applyLightingAndSky();

    // 3. Render 3D World Objects
    drawSkyAndClouds();
    drawAllClouds();
    drawEnvironment();
    drawHouses();
    drawTowerBlocks();
    drawCollectibles();
    drawHazards();
    drawSkateboard();
    drawSkaterCharacter(gGame.player);   // <-- NEW: watak di atas skateboard
    drawParticles();
    drawSpotlightVisualCone();

    // 4. Render 2D Textured HUD, Radar & Menus
    drawHUD();

    glutSwapBuffers();
}

static void timerLoop(int value) {
    (void)value;
    int now = glutGet(GLUT_ELAPSED_TIME);
    float dt = (float)(now - gLastTimeMs) / 1000.0f;
    gLastTimeMs = now;

    // Clamp delta-time so animations remain smooth even if window is dragged
    if (dt < 0.0f)  dt = 0.0f;
    if (dt > 0.05f) dt = 0.05f;

    updateGame(dt);
    updateClouds(dt);
    glutPostRedisplay();
    glutTimerFunc(16, timerLoop, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(1160, 720);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("Skate & Seek: Nightfall - OpenGL 3D Game (IM32303)");

    // OpenGL core state
    glEnable(GL_DEPTH_TEST);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    // Initialize subsystems
    initAllTextures();
    initLighting();
    initGameWorld();
    initClouds(15);

    // Disable noisy OS key repeat so held keys stay silky smooth
    glutIgnoreKeyRepeat(1);

    // Register GLUT callbacks
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(handleKeyDown);
    glutKeyboardUpFunc(handleKeyUp);
    glutSpecialFunc(handleSpecialDown);
    glutSpecialUpFunc(handleSpecialUp);

    gLastTimeMs = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, timerLoop, 0);

    glutMainLoop();
    return 0;
}
