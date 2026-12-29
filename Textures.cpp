#include "Textures.h"
#include "GameTypes.h"
#include <math.h>
#include <stdlib.h>

static GLuint gTextureIds[TEX_COUNT];

// Deterministic hash for subtle natural grain without flicker
static unsigned char noiseHash(int x, int y, int seed) {
    unsigned int n = (unsigned int)x * 374761393u + (unsigned int)y * 668265263u + (unsigned int)seed * 1442695041u;
    n = (n ^ (n >> 13)) * 1274126177u;
    return (unsigned char)((n ^ (n >> 16)) & 0xFFu);
}

static unsigned char clampByte(int v) {
    if (v < 0) return 0;
    if (v > 255) return 255;
    return (unsigned char)v;
}

static void uploadTexture2D(TextureId id, const unsigned char* data, int w, int h, bool repeat) {
    glBindTexture(GL_TEXTURE_2D, gTextureIds[id]);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, w, h, GL_RGB, GL_UNSIGNED_BYTE, data);
}

void initAllTextures() {
    glGenTextures(TEX_COUNT, gTextureIds);
    const int S = 128;
    unsigned char buf[S * S * 3];

    // 1. Brick Wall (Warm terracotta bricks + pale mortar)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int row = y / 16;
            int offset = (row % 2) ? 16 : 0;
            int bx = (x + offset) % 32;
            int by = y % 16;
            bool mortar = (bx < 2 || by < 2);
            int n = (int)noiseHash(x, y, 1) % 24 - 12;
            int idx = (y * S + x) * 3;
            if (mortar) {
                buf[idx]     = clampByte(212 + n / 2);
                buf[idx + 1] = clampByte(206 + n / 2);
                buf[idx + 2] = clampByte(196 + n / 2);
            } else {
                int brickTint = ((int)noiseHash((x + offset) / 32, row, 7) % 28) - 14;
                buf[idx]     = clampByte(176 + brickTint + n);
                buf[idx + 1] = clampByte(82  + brickTint / 2 + n / 2);
                buf[idx + 2] = clampByte(62  + brickTint / 3 + n / 2);
            }
        }
    }
    uploadTexture2D(TEX_BRICK_WALL, buf, S, S, true);

    // 2. White Stucco Wall (Tribute to Lab 1 House B white wall with subtle plaster grain & base trim)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int n = (int)noiseHash(x, y, 2) % 14 - 7;
            int idx = (y * S + x) * 3;
            bool trim = (y < 10 || y > S - 6);
            if (trim) {
                buf[idx]     = clampByte(215 + n);
                buf[idx + 1] = clampByte(218 + n);
                buf[idx + 2] = clampByte(224 + n);
            } else {
                buf[idx]     = clampByte(242 + n);
                buf[idx + 1] = clampByte(244 + n);
                buf[idx + 2] = clampByte(248 + n);
            }
        }
    }
    uploadTexture2D(TEX_STUCCO_WALL, buf, S, S, true);

    // 3. Cream Siding Wall (Horizontal clapboard siding for neighborhood variety)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int plankY = y % 16;
            int shade = (plankY < 2) ? -28 : (plankY * 2 - 12);
            int n = (int)noiseHash(x, y, 3) % 10 - 5;
            int idx = (y * S + x) * 3;
            buf[idx]     = clampByte(236 + shade + n);
            buf[idx + 1] = clampByte(222 + shade + n);
            buf[idx + 2] = clampByte(192 + shade + n);
        }
    }
    uploadTexture2D(TEX_CREAM_WALL, buf, S, S, true);

    // 4. Dark Slate Roof Shingles (Lab 1 House B dark roof in textured 3D!)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int row = y / 16;
            int offset = (row % 2) ? 12 : 0;
            int sx = (x + offset) % 24;
            int sy = y % 16;
            int seam = (sy < 2 || sx < 2) ? -22 : (sy - 8);
            int n = (int)noiseHash(x, y, 4) % 16 - 8;
            int idx = (y * S + x) * 3;
            buf[idx]     = clampByte(56 + seam + n);
            buf[idx + 1] = clampByte(62 + seam + n);
            buf[idx + 2] = clampByte(74 + seam + n);
        }
    }
    uploadTexture2D(TEX_ROOF_SHINGLE, buf, S, S, true);

    // 5. Warm Clay Roof Tiles
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int row = y / 16;
            int offset = (row % 2) ? 12 : 0;
            int sx = (x + offset) % 24;
            int sy = y % 16;
            float wave = sinf((sx / 24.0f) * 2.0f * PI_F) * 18.0f;
            int seam = (sy < 2) ? -32 : 0;
            int n = (int)noiseHash(x, y, 5) % 14 - 7;
            int idx = (y * S + x) * 3;
            buf[idx]     = clampByte(178 + (int)wave + seam + n);
            buf[idx + 1] = clampByte(78  + (int)(wave * 0.6f) + seam + n);
            buf[idx + 2] = clampByte(54  + (int)(wave * 0.4f) + seam + n);
        }
    }
    uploadTexture2D(TEX_ROOF_CLAY, buf, S, S, true);

    // 6. Red Paneled Wooden Door (Tribute to Lab 1 House B red door + golden knob)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool border = (x < 8 || x > S - 9 || y < 8 || y > S - 9);
            bool panel1 = (x > 20 && x < S - 21 && y > 18 && y < 56);
            bool panel2 = (x > 20 && x < S - 21 && y > 70 && y < 110);
            int grain = (int)(sinf(x * 0.35f) * 8.0f) + ((int)noiseHash(x, y / 4, 6) % 12 - 6);
            int r = 185 + grain;
            int g = 42  + grain / 2;
            int b = 36  + grain / 2;
            if (border) { r -= 35; g -= 15; b -= 12; }
            else if (panel1 || panel2) { r += 16; g += 8; b += 6; }

            // Brass doorknob on right middle
            float dx = (float)x - 102.0f;
            float dy = (float)y - 62.0f;
            if (dx * dx + dy * dy < 36.0f) {
                r = 240; g = 205; b = 75;
            }
            buf[idx]     = clampByte(r);
            buf[idx + 1] = clampByte(g);
            buf[idx + 2] = clampByte(b);
        }
    }
    uploadTexture2D(TEX_WOOD_DOOR, buf, S, S, false);

    // 7. Day Glass Window (Tribute to Lab 1 blue windows with crisp white frame & sky sheen)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool frame = (x < 9 || x > S - 10 || y < 9 || y > S - 10 ||
                         (x > 60 && x < 68) || (y > 60 && y < 68));
            if (frame) {
                buf[idx] = 240; buf[idx + 1] = 242; buf[idx + 2] = 245;
            } else {
                int diag = (x + y > 96 && x + y < 120) ? 45 : 0;
                int grad = (y * 60) / S;
                buf[idx]     = clampByte(48  + diag + grad / 3);
                buf[idx + 1] = clampByte(132 + diag + grad / 2);
                buf[idx + 2] = clampByte(220 + diag / 2);
            }
        }
    }
    uploadTexture2D(TEX_WINDOW_DAY, buf, S, S, false);

    // 8. Night Glowing Window (Warm cozy interior glow during Night Search Mode!)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool frame = (x < 9 || x > S - 10 || y < 9 || y > S - 10 ||
                         (x > 60 && x < 68) || (y > 60 && y < 68));
            if (frame) {
                buf[idx] = 85; buf[idx + 1] = 75; buf[idx + 2] = 68;
            } else {
                float cx = (x - 64.0f) / 64.0f;
                float cy = (y - 64.0f) / 64.0f;
                float dist = sqrtf(cx * cx + cy * cy);
                int glow = (int)((1.0f - dist * 0.45f) * 60.0f);
                buf[idx]     = clampByte(225 + glow / 2);
                buf[idx + 1] = clampByte(178 + glow);
                buf[idx + 2] = clampByte(82  + glow / 2);
            }
        }
    }
    uploadTexture2D(TEX_WINDOW_NIGHT, buf, S, S, false);

    // 9. Road Asphalt (Textured dark gray road with crisp dashed center stripe)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            int n = (int)noiseHash(x, y, 9) % 26 - 13;
            bool edgeLine = (x >= 4 && x <= 7) || (x >= S - 8 && x <= S - 5);
            bool centerDash = (x >= 62 && x <= 65) && ((y % 32) < 18);
            if (centerDash) {
                buf[idx] = 240; buf[idx + 1] = 205; buf[idx + 2] = 70;
            } else if (edgeLine) {
                buf[idx] = 220; buf[idx + 1] = 222; buf[idx + 2] = 225;
            } else {
                buf[idx]     = clampByte(62 + n);
                buf[idx + 1] = clampByte(65 + n);
                buf[idx + 2] = clampByte(70 + n);
            }
        }
    }
    uploadTexture2D(TEX_ASPHALT, buf, S, S, true);

    // 10. Grass Lawn (Vibrant neighborhood turf — nod to Lab 1's green ground)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            int n1 = (int)noiseHash(x, y, 10) % 32 - 16;
            int n2 = (int)noiseHash(x / 4, y / 4, 11) % 22 - 11;
            buf[idx]     = clampByte(64  + n1 / 2 + n2 / 2);
            buf[idx + 1] = clampByte(152 + n1 + n2);
            buf[idx + 2] = clampByte(62  + n1 / 2 + n2 / 3);
        }
    }
    uploadTexture2D(TEX_GRASS, buf, S, S, true);

    // 11. Concrete Sidewalk Tiles
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool seam = (x % 32 < 2 || y % 32 < 2);
            int n = (int)noiseHash(x, y, 12) % 16 - 8;
            int base = seam ? 148 : 196;
            buf[idx]     = clampByte(base + n);
            buf[idx + 1] = clampByte(base - 2 + n);
            buf[idx + 2] = clampByte(base - 6 + n);
        }
    }
    uploadTexture2D(TEX_SIDEWALK, buf, S, S, true);

    // 12. Skateboard Grip Tape (Charcoal grit + bright cyan/orange center racing stripes)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            int grit = (int)noiseHash(x, y, 13) % 28 - 14;
            bool stripeCenter = (x >= 58 && x <= 70);
            bool stripeAccent = (x >= 52 && x <= 55) || (x >= 73 && x <= 76);
            bool noseMark = (y > 96 && y < 104 && x > 32 && x < 96);
            if (stripeCenter || noseMark) {
                buf[idx]     = clampByte(255 + grit / 3);
                buf[idx + 1] = clampByte(130 + grit / 2);
                buf[idx + 2] = clampByte(35  + grit / 3);
            } else if (stripeAccent) {
                buf[idx]     = clampByte(40  + grit / 3);
                buf[idx + 1] = clampByte(220 + grit / 3);
                buf[idx + 2] = clampByte(245 + grit / 3);
            } else {
                buf[idx]     = clampByte(38 + grit);
                buf[idx + 1] = clampByte(40 + grit);
                buf[idx + 2] = clampByte(45 + grit);
            }
        }
    }
    uploadTexture2D(TEX_SKATE_GRIP, buf, S, S, false);

    // 13. Skateboard Maple Wood Underside
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            float grain = sinf(x * 0.25f + sinf(y * 0.08f) * 2.0f) * 14.0f;
            buf[idx]     = clampByte(198 + (int)grain);
            buf[idx + 1] = clampByte(142 + (int)(grain * 0.8f));
            buf[idx + 2] = clampByte(86  + (int)(grain * 0.5f));
        }
    }
    uploadTexture2D(TEX_SKATE_WOOD, buf, S, S, true);

    // 14. Tech Cube Texture (Grayscale/white base so Lab 2 Blue/Red/Green/Yellow glColor3f tints crisply!)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool outerBevel = (x < 8 || x > S - 9 || y < 8 || y > S - 9);
            bool innerFrame = ((x >= 18 && x <= 22) || (x >= S - 23 && x <= S - 19) ||
                               (y >= 18 && y <= 22) || (y >= S - 23 && y <= S - 19)) &&
                               (x >= 18 && x <= S - 19 && y >= 18 && y <= S - 19);
            bool diagBrace = (abs(x - y) < 4 || abs((S - 1 - x) - y) < 4) &&
                             (x > 22 && x < S - 23 && y > 22 && y < S - 23);
            int val = 232;
            if (outerBevel) val = 175;
            else if (innerFrame) val = 255;
            else if (diagBrace) val = 200;
            else {
                int n = (int)noiseHash(x, y, 14) % 12 - 6;
                val = 230 + n;
            }
            buf[idx] = clampByte(val);
            buf[idx + 1] = clampByte(val);
            buf[idx + 2] = clampByte(val);
        }
    }
    uploadTexture2D(TEX_CUBE_TECH, buf, S, S, false);

    // 15. Phantom Night Cube Texture (Mystical starlight rune & neon circuit)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            float dx = (float)x - 64.0f;
            float dy = (float)y - 64.0f;
            float dist = sqrtf(dx * dx + dy * dy);
            bool ring = (fabsf(dist - 40.0f) < 4.5f) || (fabsf(dist - 22.0f) < 3.5f);
            bool cross = (fabsf(dx) < 3.5f || fabsf(dy) < 3.5f) && dist < 44.0f;
            bool border = (x < 6 || x > S - 7 || y < 6 || y > S - 7);
            if (ring || cross || border) {
                buf[idx] = 170; buf[idx + 1] = 248; buf[idx + 2] = 255;
            } else {
                int glow = (int)((1.0f - dist / 90.0f) * 90.0f);
                buf[idx]     = clampByte(75  + glow / 2);
                buf[idx + 1] = clampByte(42  + glow / 2);
                buf[idx + 2] = clampByte(155 + glow);
            }
        }
    }
    uploadTexture2D(TEX_CUBE_PHANTOM, buf, S, S, false);

    // 16. Perimeter Wooden Fence Texture
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool slatGap = (x % 16 < 2);
            bool rail = (y > 28 && y < 40) || (y > 88 && y < 100);
            int n = (int)noiseHash(x, y, 16) % 16 - 8;
            if (rail) {
                buf[idx] = clampByte(142 + n); buf[idx + 1] = clampByte(96 + n); buf[idx + 2] = clampByte(58 + n);
            } else if (slatGap) {
                buf[idx] = 68; buf[idx + 1] = 46; buf[idx + 2] = 28;
            } else {
                buf[idx] = clampByte(168 + n); buf[idx + 1] = clampByte(116 + n); buf[idx + 2] = clampByte(72 + n);
            }
        }
    }
    uploadTexture2D(TEX_FENCE_WOOD, buf, S, S, true);

    // 17. Textured 2D HUD Banner Panel (Sleek deep-navy metallic gradient with neon border)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool border = (x < 3 || x > S - 4 || y < 3 || y > S - 4);
            bool scanline = (y % 4 == 0);
            if (border) {
                buf[idx] = 65; buf[idx + 1] = 215; buf[idx + 2] = 250;
            } else {
                int grad = (y * 30) / S;
                int sc = scanline ? -6 : 0;
                buf[idx]     = clampByte(16 + grad / 2 + sc);
                buf[idx + 1] = clampByte(26 + grad + sc);
                buf[idx + 2] = clampByte(48 + grad + sc);
            }
        }
    }
    uploadTexture2D(TEX_HUD_BANNER, buf, S, S, false);

    // 18. Textured 2D Minimap Radar Background (Dark radar grid with glowing border)
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int idx = (y * S + x) * 3;
            bool border = (x < 3 || x > S - 4 || y < 3 || y > S - 4);
            bool grid = (x % 16 == 0 || y % 16 == 0);
            float dx = (float)x - 64.0f;
            float dy = (float)y - 64.0f;
            float r = sqrtf(dx * dx + dy * dy);
            bool radarRing = (fabsf(r - 30.0f) < 1.2f) || (fabsf(r - 56.0f) < 1.2f);
            if (border) {
                buf[idx] = 95; buf[idx + 1] = 220; buf[idx + 2] = 255;
            } else if (radarRing) {
                buf[idx] = 36; buf[idx + 1] = 92; buf[idx + 2] = 115;
            } else if (grid) {
                buf[idx] = 22; buf[idx + 1] = 48; buf[idx + 2] = 64;
            } else {
                buf[idx] = 12; buf[idx + 1] = 24; buf[idx + 2] = 36;
            }
        }
    }
    uploadTexture2D(TEX_MINIMAP_BG, buf, S, S, false);
}

GLuint getTexture(TextureId id) {
    return gTextureIds[id];
}
