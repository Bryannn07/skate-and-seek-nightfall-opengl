#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

void initGameWorld();
void resetGameSession(bool startPlaying);
void resetCamera();
void updateGame(float dt);
void applyCamera();

// Input handlers registered with GLUT
void handleKeyDown(unsigned char key, int x, int y);
void handleKeyUp(unsigned char key, int x, int y);
void handleSpecialDown(int key, int x, int y);
void handleSpecialUp(int key, int x, int y);

#endif // GAME_LOGIC_H
