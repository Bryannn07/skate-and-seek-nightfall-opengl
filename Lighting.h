#ifndef LIGHTING_H
#define LIGHTING_H

void initLighting();
void updateSpotlightTransform();
void applyLightingAndSky();
bool isPointInSpotlight(float px, float py, float pz);
void drawSpotlightVisualCone();

#endif // LIGHTING_H
