#pragma once
#include <stdlib.h>
#include <glut.h> 

extern float vase_rotation_angle;
extern GLuint texSun, texMercury, texVenus, texEarth, texMars, texJupiter, texSaturn, texUranus, texNeptune;


void drawScienceRoom(GLuint textureFloor, GLuint textureWall);
void drawDNAHelix();
void drawAtomModel();
void drawNewtonsCradle();
void drawTeslaCoil(GLuint textureCoil);
void drawHoloSolarSystem();
void drawSkyDome(float radius);
