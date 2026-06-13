#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <glut.h>
#include <SOIL2.h>
#include "ScienceRoom.h"
#include <string>


// --- Window and Camera Variables (unchanged) ---
int win_posx = 100, win_posy = 100;
int win_width = 720, win_height = 480;

float ex = 2.0f, ey = 2.0f, ez = 8.0f;
float cx = 0.0f, cy = 0.0f, cz = 0.0f;
float upx = 0.0f, upy = 1.0f, upz = 0.0f;
float fovy = 60.0f, z_near = 0.1f, z_far = 500.0f;

float cam_lx = 0.0f, cam_ly = 0.0f, cam_lz = 0.0f;
float cam_posx = 0.0f, cam_posy = 0.0f, cam_posz = 0.0f;
float cam_rotx = 0.0f, cam_roty = 0.0f, cam_rotz = 0.0f;

float move_step = 0.1f;
float rot_step = 1.0f; // --- NEW: A separate step for rotation

float vase_rotation_angle = 0.0f;
float sword_rotation_angle = 0.0f;


float door_angle = 0.0f;       
bool isDoorOpen = false;       
float door_speed = 2.0f;       

//for texture image
GLuint textureImage1;
GLuint textureFloor;
GLuint textureWall;
GLuint textureHilt;
GLuint textureShield;
GLuint textureAxe;
GLuint textureCoil;
GLuint texSky;

//solar textures
GLuint texSun, texMercury, texVenus, texEarth, texMars, texJupiter, texSaturn, texUranus, texNeptune;

float holoTimer = 0.0f;


GLfloat light_pos[] = { 0.0f,10.0f,-10.0f,1.0f };
GLfloat light1_pos[] = { 6.0f,1.5f,0.0f,1.0f };
GLfloat light2_pos[] = { 7.0f,1.5f,-6.0f,1.0f };
GLfloat light3_pos[] = { 0.0f,10.0f,-10.0f,1.0f };


void SkyTexture() {
	texSky = SOIL_load_OGL_texture(
		"sky.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texSky) {
		printf("Sky Texture loading failed: %s\n", SOIL_last_result());
	}

}


void NeptuneTexture() {
	texNeptune = SOIL_load_OGL_texture(
		"neptune.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texNeptune) {
		printf("texNeptune Texture loading failed: %s\n", SOIL_last_result());
	}

}

void UranusTexture() {
	texUranus = SOIL_load_OGL_texture(
		"uranus.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texUranus) {
		printf("texUranus Texture loading failed: %s\n", SOIL_last_result());
	}

}

void SaturnTexture() {
	texSaturn = SOIL_load_OGL_texture(
		"saturn.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texSaturn) {
		printf("texSaturn Texture loading failed: %s\n", SOIL_last_result());
	}

}

void JupiterTexture() {
	texJupiter = SOIL_load_OGL_texture(
		"jupiter.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texJupiter) {
		printf("texJupiter Texture loading failed: %s\n", SOIL_last_result());
	}

}

void MarsTexture() {
	texMars = SOIL_load_OGL_texture(
		"mars.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texMars) {
		printf("texMars Texture loading failed: %s\n", SOIL_last_result());
	}

}

void EarthTexture() {
	texEarth = SOIL_load_OGL_texture(
		"earth.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texEarth) {
		printf("texEarth Texture loading failed: %s\n", SOIL_last_result());
	}

}

void VenusTexture() {
	texVenus = SOIL_load_OGL_texture(
		"venus.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texVenus) {
		printf("texVenus Texture loading failed: %s\n", SOIL_last_result());
	}

}

void MercuryTexture() {
	texMercury = SOIL_load_OGL_texture(
		"mercury.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texMercury) {
		printf("Mercury Texture loading failed: %s\n", SOIL_last_result());
	}

}

void SunTexture() {
	texSun = SOIL_load_OGL_texture(
		"sun.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!texSun) {
		printf("Sun Texture loading failed: %s\n", SOIL_last_result());
	}

}

void loadTexture1() {
	textureImage1 = SOIL_load_OGL_texture(
		"vase.png",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!textureImage1) {
		printf("Texture loading failed: %s\n", SOIL_last_result());
	}

}

void loadTextureFloor() {
	textureFloor = SOIL_load_OGL_texture(
		"floor.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
	);

	if (!textureFloor) {
		printf("Floor Texture Loading Failed : %s\n", SOIL_last_result());
	}

}

void loadTextureWall() {
	textureWall = SOIL_load_OGL_texture(
		"wall.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
	);

	if (!textureWall) {
		printf("Wall texture Loading Fail: %s\n", SOIL_last_result());
	}

}

void loadTextureHilt() {
	textureHilt = SOIL_load_OGL_texture(
		"hilt.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
	);

	if (!textureHilt) {
		printf("Hilt Texture Loading Failed: %s\n", SOIL_last_result());
	}
}

void loadTextureShield() {
	textureShield = SOIL_load_OGL_texture(
		"shield_2.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
	);

	if (!textureShield) {
		printf("Shield Texture loading failed: %s\n", SOIL_last_result());
	}

}

void loadTextureAxe() {
	textureAxe = SOIL_load_OGL_texture(
		"axe.jpg",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
	);

	if (!textureAxe) {
		printf("Axe Texture Loading Failed: %s\n", SOIL_last_result());
	}
}

void loadTextureCoil() {
	textureCoil = SOIL_load_OGL_texture(
		"coil.png",
		SOIL_LOAD_AUTO,
		SOIL_CREATE_NEW_ID,
		SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y
	);
	if (!textureCoil) {
		printf("Coil Texture loading failed: %s\n", SOIL_last_result());
	}

}


void renderBitmapString(float x, float y, void* font, const char* string) {
	glRasterPos2f(x, y);
	while (*string) {
		glutBitmapCharacter(font, *string);
		string++;
	}
}


void displayLabel() {
	// Save current projection and modelview matrices
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, win_width, 0, win_height); // Match window size

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glDisable(GL_DEPTH_TEST); // Ensure text appears on top
	glDisable(GL_LIGHTING);   // --- NEW: Disable lighting for 2D text
	glColor3f(1.0f, 1.0f, 0.8f);

	void* font = GLUT_BITMAP_8_BY_13;
	float x = 10.0f;
	float y = win_height - 20.0f; // Top-left
	int line_height = 18;

	renderBitmapString(x, y, font, "W/S: Move Forward / Backward");
	renderBitmapString(x, y -= line_height, font, "A/D: Strafe Left / Right");
	renderBitmapString(x, y -= line_height, font, "Q/E: Move Up / Down");
	renderBitmapString(x, y -= line_height, font, "Arrow Keys: Rotate Camera (Pitch/Yaw)");
	renderBitmapString(x, y -= line_height, font, "Shift + Left/Right: Rotate Camera (Roll)");
	renderBitmapString(x, y -= line_height, font, "ESC: Exit Program");

	glEnable(GL_DEPTH_TEST); // Restore depth test
	glEnable(GL_LIGHTING);    // --- NEW: Re-enable lighting

	// Restore matrices
	glMatrixMode(GL_PROJECTION);
	glPopMatrix();
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();
}


void axes() {
	glDisable(GL_LIGHTING); // --- NEW: Disable lighting for axes so they are bright
	// x axis
	glBegin(GL_LINES);
	glColor3f(1.0f, 0.0f, 0.0f); // red
	glVertex3f(-10.0f, 0.0f, 0.0f);
	glVertex3f(10.0f, 0.0f, 0.0f);
	glEnd();

	// y axis
	glBegin(GL_LINES);
	glColor3f(0.0f, 1.0f, 0.0f); // green
	glVertex3f(0.0f, -10.0f, 0.0f);
	glVertex3f(0.0f, 10.0f, 0.0f);
	glEnd();

	// z axis
	glBegin(GL_LINES);
	glColor3f(0.0f, 0.0f, 1.0f); // blue
	glVertex3f(0.0f, 0.0f, -10.0f);
	glVertex3f(0.0f, 0.0f, 10.0f);
	glEnd();
	glEnable(GL_LIGHTING); // --- NEW: Re-enable lighting
}

void drawRoom() {
	glPushMatrix();

	// --- 1. FLOOR ---
	glColor3f(1.0f, 1.0f, 1.0f);
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureFloor);

	glBegin(GL_QUADS);
	glNormal3f(0.0, 1.0, 0.0);
	float texture_scale = 5.0f;
	glTexCoord2f(0.0f, texture_scale); glVertex3f(-10.0, 0.0, 10.0);
	glTexCoord2f(texture_scale, texture_scale); glVertex3f(10.0, 0.0, 10.0);
	glTexCoord2f(texture_scale, 0.0f); glVertex3f(10.0, 0.0, -30.0);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0, 0.0, -30.0);
	glEnd();

	glDisable(GL_TEXTURE_2D);


	// --- 2. WALLS ---
	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureWall);

	// Back wall
	glColor3f(1.0f, 1.0f, 1.0f);
	glNormal3f(0.0, 0.0, 1.0);

	// Left Wall Section
	glBegin(GL_QUADS);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0, 0.0, -30.0);
	glTexCoord2f(0.4f, 0.0f); glVertex3f(-2.0, 0.0, -30.0);
	glTexCoord2f(0.4f, 1.0f); glVertex3f(-2.0, 10.0, -30.0);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(-10.0, 10.0, -30.0);
	glEnd();

	// Right Wall Section
	glBegin(GL_QUADS);
	glTexCoord2f(0.6f, 0.0f); glVertex3f(2.0, 0.0, -30.0);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(10.0, 0.0, -30.0);
	glTexCoord2f(1.0f, 1.0f); glVertex3f(10.0, 10.0, -30.0);
	glTexCoord2f(0.6f, 1.0f); glVertex3f(2.0, 10.0, -30.0);
	glEnd();

	// Top Header (Above Door)
	glBegin(GL_QUADS);
	glTexCoord2f(0.4f, 0.6f); glVertex3f(-2.0, 4.0, -30.0);
	glTexCoord2f(0.6f, 0.6f); glVertex3f(2.0, 4.0, -30.0);
	glTexCoord2f(0.6f, 1.0f); glVertex3f(2.0, 10.0, -30.0);
	glTexCoord2f(0.4f, 1.0f); glVertex3f(-2.0, 10.0, -30.0);
	glEnd();

	// Left wall
	glBegin(GL_QUADS);
	glNormal3f(0.75, 0.0, 0.0);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0, 0.0, -30.0);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(-10.0, 10.0, -30.0);
	glTexCoord2f(1.0f, 1.0f); glVertex3f(-10.0, 10.0, 10.0);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(-10.0, 0.0, 10.0);
	glEnd();

	// Right wall
	glBegin(GL_QUADS);
	glNormal3f(-1.0, 0.0, 0.0);
	glTexCoord2f(1.0f, 0.0f); glVertex3f(10.0, 0.0, 10.0);
	glTexCoord2f(1.0f, 1.0f); glVertex3f(10.0, 10.0, 10.0);
	glTexCoord2f(0.0f, 1.0f); glVertex3f(10.0, 10.0, -30.0);
	glTexCoord2f(0.0f, 0.0f); glVertex3f(10.0, 0.0, -30.0);
	glEnd();

	glDisable(GL_TEXTURE_2D);


	// --- 3. ROOF (GLASS SKYLIGHT) ---
	// Instead of a solid block, we draw a frame and then the glass.

	

    GLfloat frame_diff[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat frame_spec[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, frame_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, frame_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 30.0f);

    glLineWidth(2.0f); // Make the beams thick enough to see

    glBegin(GL_LINES);
        
        // 1. Central Beam (Running length of the room)
        glVertex3f(0.0, 10.0, -30.0); 
        glVertex3f(0.0, 10.0, 10.0);

        // 2. Cross Beams (Running width of the room)
        // Drawn every 5 units for a denser grid look
        for(float z = -30.0; z <= 10.0; z += 5.0) {
            glVertex3f(-10.0, 10.0, z);
            glVertex3f( 10.0, 10.0, z);
        }

        glVertex3f(-10.0, 10.0, -30.0);
        glVertex3f(-10.0, 10.0, 10.0);
        
        glVertex3f(10.0, 10.0, -30.0);
        glVertex3f(10.0, 10.0, 10.0);

    glEnd();

    glLineWidth(1.0f); // Reset line width to default

    
    GLfloat default_mat[] = { 0.8f, 0.8f, 0.8f, 1.0f };
	GLfloat default_spec[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, default_mat);
    glMaterialfv(GL_FRONT, GL_SPECULAR,default_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);

    glPopMatrix();
}

void drawPedestal() {
	glPushMatrix();
	glColor3f(0.3f, 0.2f, 0.15f); // --- NEW: Dark brown color for the pedestal
	glScalef(1.0, 1.5, 1.0);
	glTranslatef(0.0, 0.5, 0.0);
	glutSolidCube(1.0);

	// --- RESET MATERIAL ---
	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);

	glPopMatrix();
}

void drawSculpture() {
	glPushMatrix();

	glColor3f(1.0f, 1.0f, 1.0f);

	glBindTexture(GL_TEXTURE_2D, textureImage1);
	glEnable(GL_TEXTURE_2D);

	glTranslatef(0.0, 2.0f, 0.0);

	glRotatef(vase_rotation_angle, 0.0f, 1.0f, 0.0f);

	GLUquadric* quad = gluNewQuadric();

	gluQuadricTexture(quad, GL_TRUE);


	// --- Base of the Urn ---
	glPushMatrix();
	glRotatef(90, 1.0, 0.0, 0.0);
	gluCylinder(quad, 0.3, 0.4, 0.2, 32, 1);
	glPopMatrix();


	glPushMatrix();
	glTranslatef(0.0, 0.7, 0.0);
	glScalef(0.6f, 0.8f, 0.6f);
	gluSphere(quad, 1.0, 32, 32);
	glPopMatrix();


	glPushMatrix();
	glTranslatef(0.0, 1.7, 0.0);
	glRotatef(90, 1.0, 0.0, 0.0);
	gluCylinder(quad, 0.3, 0.4, 0.5, 32, 1);
	glPopMatrix();

	// --- Rim of the Urn ---
	glPushMatrix();
	glTranslatef(0.0, 1.8, 0.0);
	glRotatef(90, 1.0, 0.0, 0.0);
	gluCylinder(quad, 0.4, 0.3, 0.1, 32, 1);
	glPopMatrix();

	gluDeleteQuadric(quad);

	glDisable(GL_TEXTURE_2D);

	glPopMatrix();
}

void drawSword() {
	glPushMatrix();

	glTranslatef(0.0, 2.5, 0.0);
	glRotatef(-25, 0.0, 0.0, 1.0);

	glRotatef(sword_rotation_angle, 0.0f, 1.0f, 0.0f);

	
	GLfloat mat_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };    // Low ambient reflection
	GLfloat mat_diffuse[] = { 0.6f, 0.6f, 0.6f, 1.0f };    // Grey diffuse color
	GLfloat mat_specular[] = { 0.9f, 0.9f, 0.9f, 1.0f };   // Bright white specular highlight
	GLfloat mat_shininess[] = { 80.0f };                  // A high shininess value for a sharp highlight

	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	glBegin(GL_QUADS);

	// Left edge
	glVertex3f(-0.15f, 0.0f, 0.0f); // v1
	glVertex3f(-0.15f, 1.8f, 0.0f); // v7
	glVertex3f(-0.05f, 1.6f, 0.0f); // v5
	glVertex3f(-0.05f, 0.2f, 0.0f); // v3

	// Right edge
	glVertex3f(0.15f, 0.0f, 0.0f);  // v2
	glVertex3f(0.05f, 0.2f, 0.0f);  // v4
	glVertex3f(0.05f, 1.6f, 0.0f);  // v6
	glVertex3f(0.15f, 1.8f, 0.0f);  // v8
	glEnd();

	glBegin(GL_TRIANGLES);


	// Tip of the blade
	glVertex3f(-0.15f, 1.8f, 0.0f); // v7
	glVertex3f(0.15f, 1.8f, 0.0f); // v8
	glVertex3f(0.0f, 2.2f, 0.0f); // v9 (The sharp point)
	glEnd();


	// draw the same polygons again but with vertices in reverse order
	// and a flipped normal, so the back side is visible and lit correctly.
	glBegin(GL_QUADS);

	// Left edge (reversed order)
	glVertex3f(-0.15f, 0.0f, 0.0f); // v1
	glVertex3f(-0.05f, 0.2f, 0.0f); // v3
	glVertex3f(-0.05f, 1.6f, 0.0f); // v5
	glVertex3f(-0.15f, 1.8f, 0.0f); // v7

	// Right edge (reversed order)
	glVertex3f(0.15f, 0.0f, 0.0f);  // v2
	glVertex3f(0.15f, 1.8f, 0.0f);  // v8
	glVertex3f(0.05f, 1.6f, 0.0f);  // v6
	glVertex3f(0.05f, 0.2f, 0.0f);  // v4
	glEnd();

	glBegin(GL_TRIANGLES);


	// Tip of the blade (reversed order)
	glVertex3f(-0.15f, 1.8f, 0.0f); // v7
	glVertex3f(0.0f, 2.2f, 0.0f); // v9
	glVertex3f(0.15f, 1.8f, 0.0f); // v8
	glEnd();

	// RESET MATERIAL for other parts
	// This stops the crossguard and hilt from becoming metallic too.
	GLfloat default_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat default_diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
	GLfloat default_specular[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	GLfloat default_shininess[] = { 0.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, default_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, default_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, default_shininess);

	// Crossguard Center
	glPushMatrix();
	glColor3f(0.8f, 0.6f, 0.2f);
	glScalef(0.6f, 0.1f, 0.1f);
	glutSolidCube(1.0);
	glPopMatrix();

	// Crossguard Ends
	GLUquadric* quad_guard = gluNewQuadric();
	glColor3f(0.8f, 0.6f, 0.2f); // Same color

	// Right side sphere
	glPushMatrix();
	glTranslatef(0.3f, 0.0f, 0.0f);
	gluSphere(quad_guard, 0.08, 16, 16);
	glPopMatrix();

	// Left side sphere
	glPushMatrix();
	glTranslatef(-0.3f, 0.0f, 0.0f);
	gluSphere(quad_guard, 0.08, 16, 16);
	glPopMatrix();

	gluDeleteQuadric(quad_guard);



	GLUquadric* quad_hilt = gluNewQuadric();

	// Hilt
	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f); // White, so texture shows correctly
	glTranslatef(0.0f, -0.05f, 0.0f);
	glRotatef(90.0f, 1.0f, 0.0f, 0.0f);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureHilt);
	gluQuadricTexture(quad_hilt, GL_TRUE);
	gluCylinder(quad_hilt, 0.07, 0.04, 0.5, 16, 1);
	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	// Pommel
	glPushMatrix();
	glColor3f(0.8f, 0.6f, 0.2f); // Match the crossguard color
	glTranslatef(0.0f, -0.55f, 0.0f);
	gluSphere(quad_hilt, 0.08, 16, 16);
	glPopMatrix();

	gluDeleteQuadric(quad_hilt);

	glPopMatrix();
}


void drawShield() {
	glPushMatrix();

	glTranslatef(0.0, 2.5, 0.0);
	glRotatef(-25, 0.0, 0.0, 1.0);
	glRotatef(sword_rotation_angle, 0.0f, 1.0f, 0.0f);



	GLUquadric* quad = gluNewQuadric();

	glPushMatrix();
	glColor3f(1.0f, 1.0f, 1.0f);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureShield);
	gluQuadricTexture(quad, GL_TRUE);

	glScalef(1.0f, 1.0f, 0.2f);
	gluSphere(quad, 0.7, 32, 32); // Main body radius 0.7

	glDisable(GL_TEXTURE_2D);

	glPopMatrix();

	gluDeleteQuadric(quad);




	// The Rim 
	// A torus wraps around the edge of the shield.
	glPushMatrix();

	// Set material properties for a shiny metal look
	GLfloat mat_ambient[] = { 0.25f, 0.25f, 0.25f, 1.0f };
	GLfloat mat_diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f };
	GLfloat mat_specular[] = { 0.77f, 0.77f, 0.77f, 1.0f };
	GLfloat mat_shininess[] = { 76.8f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	glColor3f(0.7f, 0.7f, 0.7f); // Silver/Grey

	// glutSolidTorus(innerRadius, outerRadius, sides, rings)
	// The outerRadius (0.7) must match the sphere's radius above.
	glutSolidTorus(0.05, 0.7, 16, 32);
	glPopMatrix();



	// Used for deflecting blows in ancient shields.
	glPushMatrix();
	glColor3f(0.8f, 0.6f, 0.2f); // Gold/Bronze color
	glTranslatef(0.0f, 0.0f, 0.15f); // Push it slightly forward so it protrudes
	glutSolidSphere(0.2, 20, 20);
	glPopMatrix();


	// --- 4. Decorative Studs (Optional) ---
	// Small spheres placed in a cross pattern
	glColor3f(0.8f, 0.6f, 0.2f); // Gold
	float stud_dist = 0.45f;

	// Top
	glPushMatrix(); glTranslatef(0.0f, stud_dist, 0.1f); glutSolidSphere(0.05, 10, 10); glPopMatrix();
	// Bottom
	glPushMatrix(); glTranslatef(0.0f, -stud_dist, 0.1f); glutSolidSphere(0.05, 10, 10); glPopMatrix();
	// Left
	glPushMatrix(); glTranslatef(-stud_dist, 0.0f, 0.1f); glutSolidSphere(0.05, 10, 10); glPopMatrix();
	// Right
	glPushMatrix(); glTranslatef(stud_dist, 0.0f, 0.1f); glutSolidSphere(0.05, 10, 10); glPopMatrix();


	// --- Reset Material to default ---
	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);

	glPopMatrix();
}

void drawChalice() {
	glPushMatrix();

	glTranslatef(0.0, 2.5, 0.0);
	glRotatef(sword_rotation_angle, 0.2f, 1.0f, 0.0f);
	// Create a local quadric for this object
	GLUquadric* chaliceQuad = gluNewQuadric();
	
	

	// --- GOLD MATERIAL ---
	GLfloat mat_ambient[] = { 0.25f, 0.20f, 0.07f, 1.0f }; // Dark gold
	GLfloat mat_diffuse[] = { 0.75f, 0.60f, 0.23f, 1.0f }; // Yellow gold
	GLfloat mat_specular[] = { 0.63f, 0.56f, 0.37f, 1.0f }; // Shiny highlights
	GLfloat mat_shininess[] = { 51.2f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);

	
	glColor3f(1.0f, 0.8f, 0.2f); // Fallback color

	//The Base (Wide at bottom, tapers up)
	glPushMatrix();
	glRotatef(-90, 1.0, 0.0, 0.0);
	// gluCylinder(quad, baseRadius, topRadius, height, slices, stacks)
	gluCylinder(chaliceQuad, 0.4, 0.1, 0.2, 32, 1);
	// Close the bottom
	glRotatef(180, 1.0, 0.0, 0.0);
	gluDisk(chaliceQuad, 0.0, 0.4, 32, 1);
	glPopMatrix();

	// The Stem (Thin cylinder)
	glPushMatrix();
	glTranslatef(0.0, 0.2, 0.0);
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(chaliceQuad, 0.05, 0.05, 0.6, 16, 1);
	glPopMatrix();

	// The Decorative Node (Sphere in the middle of stem)
	glPushMatrix();
	glTranslatef(0.0, 0.5, 0.0);
	glScalef(1.0, 0.7, 1.0); // Flatten sphere slightly
	gluSphere(chaliceQuad, 0.15, 32, 32);
	glPopMatrix();

	// The Cup (Narrow at bottom, wide at top)
	glPushMatrix();
	glTranslatef(0.0, 0.8, 0.0);
	glRotatef(-90, 1.0, 0.0, 0.0);
	// Tapered cylinder: Base 0.1, Top 0.5
	gluCylinder(chaliceQuad, 0.1, 0.5, 0.8, 32, 1);

	// Close the bottom of the cup part
	gluDisk(chaliceQuad, 0.0, 0.1, 32, 1);

	glPushMatrix();
	glTranslatef(0.0, 0.0, 0.6);
	glColor3f(0.5f, 0.0f, 0.1f); // Dark Red
	glDisable(GL_LIGHTING); 
	gluDisk(chaliceQuad, 0.0, 0.4, 32, 1);
	glEnable(GL_LIGHTING);
	glPopMatrix();

	glPopMatrix();

	// RESET MATERIAL
	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);
	

	
	gluDeleteQuadric(chaliceQuad);

	glPopMatrix();
}

void drawFirePit() {
	glPushMatrix();

	glDisable(GL_COLOR_MATERIAL);

	glTranslatef(0.0, 2.0, 0.0);
	glRotatef(sword_rotation_angle, 0.0f, 1.0f, 0.0f);

	//  The Stone Ring (Base)
	// Rough, dark stone material
	GLfloat stone_amb[] = { 0.1f, 0.1f, 0.1f, 1.0f };
	GLfloat stone_diff[] = { 0.3f, 0.3f, 0.3f, 1.0f };
	GLfloat stone_spec[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // No shine
	glMaterialfv(GL_FRONT, GL_AMBIENT, stone_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, stone_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, stone_spec);


	// Draw a dark "ash" bottom inside the ring
	glPushMatrix();
	glTranslatef(0.0, -0.1, 0.0);
	glScalef(1.0, 0.1, 1.0);
	glColor3f(0.1f, 0.05f, 0.05f); // Dark ash color
	glutSolidSphere(0.7, 16, 16);
	glPopMatrix();


	// The Logs (Fuel)
	// Burnt wood material
	GLfloat wood_diff[] = { 0.4f, 0.2f, 0.1f, 1.0f };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, wood_diff);

	GLUquadric* logQuad = gluNewQuadric();

	// Log 1
	glPushMatrix();
	glRotatef(45, 0.0, 1.0, 0.0);
	glRotatef(-10, 1.0, 0.0, 0.0); // Tilt up
	glTranslatef(0.0, 0.1, -0.4);
	gluCylinder(logQuad, 0.08, 0.08, 0.8, 10, 1);
	glPopMatrix();

	// Log 2 (Crossed)
	glPushMatrix();
	glRotatef(-45, 0.0, 1.0, 0.0);
	glRotatef(-10, 1.0, 0.0, 0.0); // Tilt up
	glTranslatef(0.0, 0.1, -0.4);
	gluCylinder(logQuad, 0.08, 0.08, 0.8, 10, 1);
	glPopMatrix();

	// Log 3 (Back)
	glPushMatrix();
	glRotatef(90, 0.0, 1.0, 0.0);
	glTranslatef(0.0, 0.0, -0.3);
	gluCylinder(logQuad, 0.09, 0.09, 0.6, 10, 1);
	glPopMatrix();


	// THE FIRE (Procedural Flames)
	float flicker = (float)((int)vase_rotation_angle % 360);

	// Enable Blending for transparency
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Fire Emissive Material
	GLfloat fire_emit[] = { 1.0f, 0.6f, 0.0f, 1.0f }; // Orange glow
	glMaterialfv(GL_FRONT, GL_EMISSION, fire_emit);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, fire_emit); // Also diffuse

	// Flame Layer 1: Core (Red/Orange) 
	glPushMatrix();

	// Flicker Animation: Scale Y based on Sine wave
	float scale1 = 1.0f + 0.1f * sin(flicker * 0.1f);
	glScalef(0.6f, scale1, 0.6f);

	glBegin(GL_TRIANGLES);
	// Base (Orange, Opaque)
	glColor4f(1.0f, 0.4f, 0.0f, 0.9f);
	glVertex3f(-0.3f, 0.0f, 0.0f);
	glVertex3f(0.3f, 0.0f, 0.0f);
	// Tip (Yellow, Transparent)
	glColor4f(1.0f, 1.0f, 0.0f, 0.0f);
	glVertex3f(0.0f, 1.2f, 0.0f); // Top point
	glEnd();

	// Cross shape (draw again rotated 90 deg)
	glRotatef(90, 0.0, 1.0, 0.0);
	glBegin(GL_TRIANGLES);
	glColor4f(1.0f, 0.4f, 0.0f, 0.9f);
	glVertex3f(-0.3f, 0.0f, 0.0f);
	glVertex3f(0.3f, 0.0f, 0.0f);
	glColor4f(1.0f, 1.0f, 0.0f, 0.0f);
	glVertex3f(0.0f, 1.2f, 0.0f);
	glEnd();
	glPopMatrix();


	// Flame Layer 2: Inner (Yellow/White) 
	glPushMatrix();
	// Faster flicker
	float scale2 = 0.8f + 0.15f * cos(flicker * 0.2f);
	glScalef(0.4f, scale2, 0.4f);
	glRotatef(flicker * 2.0f, 0.0, 1.0, 0.0); // Spin slowly

	glBegin(GL_TRIANGLES);
	glColor4f(1.0f, 0.8f, 0.0f, 0.9f); // Bright Yellow
	glVertex3f(-0.25f, 0.0f, 0.0f);
	glVertex3f(0.25f, 0.0f, 0.0f);
	glColor4f(1.0f, 1.0f, 1.0f, 0.3f); // White/Transparent tip
	glVertex3f(0.0f, 1.0f, 0.0f);
	glEnd();
	glPopMatrix();

	
	
	// Reset Emission so other objects don't glow
	GLfloat no_emit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_EMISSION, no_emit);

	glDisable(GL_BLEND);
	gluDeleteQuadric(logQuad);

	glEnable(GL_COLOR_MATERIAL);

	glPopMatrix();
}


// Helper to calculate lighting normals for custom triangles
void setNormal(float x1, float y1, float z1,
	float x2, float y2, float z2,
	float x3, float y3, float z3) {
	float ux = x2 - x1, uy = y2 - y1, uz = z2 - z1;
	float vx = x3 - x1, vy = y3 - y1, vz = z3 - z1;

	// Cross Product
	float nx = uy * vz - uz * vy;
	float ny = uz * vx - ux * vz;
	float nz = ux * vy - uy * vx;

	// Normalize
	float len = sqrt(nx * nx + ny * ny + nz * nz);
	if (len > 0) glNormal3f(nx / len, ny / len, nz / len);
}


void drawVikingAxe() {
	glPushMatrix();

	
	glDisable(GL_COLOR_MATERIAL);

	// --- GLOBAL SCALE ---
	glScalef(0.4f, 0.4f, 0.4f);

	GLUquadric* axeQuad = gluNewQuadric();
	gluQuadricNormals(axeQuad, GLU_SMOOTH);
	gluQuadricTexture(axeQuad, GL_TRUE);

	// --- 2. THE HANDLE (Authentic Wood) ---
	glPushMatrix();
	GLfloat wood_amb[] = { 0.5f, 0.4f, 0.3f, 1.0f };
	GLfloat wood_diff[] = { 0.6f, 0.5f, 0.4f, 1.0f };
	GLfloat wood_spec[] = { 0.1f, 0.1f, 0.1f, 1.0f };
	GLfloat wood_shine[] = { 5.0f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, wood_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, wood_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, wood_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, wood_shine);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureAxe);

	// Draw Shaft (Slightly thicker near top for strength)
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(axeQuad, 0.14, 0.18, 5.0, 16, 5);

	// Caps
	gluDisk(axeQuad, 0.0, 0.14, 16, 1);
	glTranslatef(0.0, 0.0, 5.0);
	gluDisk(axeQuad, 0.0, 0.18, 16, 1);

	glDisable(GL_TEXTURE_2D);
	glPopMatrix();

	// --- 3. THE GRIP (Leather Wrap) ---
	glPushMatrix();
	glTranslatef(0.0, 1.0, 0.0);
	glRotatef(-90, 1.0, 0.0, 0.0);

	GLfloat rope_diff[] = { 0.5f, 0.4f, 0.3f, 1.0f };
	glMaterialfv(GL_FRONT, GL_DIFFUSE, rope_diff);

	for (int i = 0; i < 15; i++) {
		glTranslatef(0.0, 0.0, 0.08);
		glutSolidTorus(0.02, 0.19, 8, 16);
	}
	glPopMatrix();


	// THE BLADE 

	// Steel Material
	GLfloat steel_amb[] = { 0.3f, 0.3f, 0.35f, 1.0f };
	GLfloat steel_diff[] = { 0.6f, 0.6f, 0.7f, 1.0f }; // Blue-ish steel
	GLfloat steel_spec[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Sharp highlights
	GLfloat steel_shine[] = { 60.0f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, steel_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, steel_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, steel_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, steel_shine);

	glPushMatrix();
	glTranslatef(0.0, 4.5, 0.0); // Top of handle

	
	float v[11][2] = {
		{0.14,  0.15}, // 0: Neck Top (Tight to handle)
		{0.35,  0.25}, // 1: Top Arch Start
		{0.70,  0.80}, // 2: Top Arch Sweep
		{0.95,  1.10}, // 3: Top Tip (Sharp Point)
		{1.05,  0.60}, // 4: Cutting Edge Top
		{1.08,  0.00}, // 5: Cutting Edge Center (Slight curve)
		{1.05, -0.60}, // 6: Cutting Edge Bottom
		{0.95, -1.10}, // 7: Bottom Tip (Beard Point)
		{0.70, -0.80}, // 8: Bottom Arch Sweep
		{0.35, -0.25}, // 9: Bottom Arch Start
		{0.14, -0.15}  // 10: Neck Bottom (Tight to handle)
	};

	float center_thick = 0.07f; // Thinner, sharper blade

	// Draw Double Blade
	for (int side = -1; side <= 1; side += 2) {
		glPushMatrix();
		glScalef((float)side, 1.0, 1.0);

		// --- A. FRONT FACE (Forged Bevel) ---
		glBegin(GL_TRIANGLES);
		// Center of Mass (Cheek)
		// MOVED CLOSER TO HANDLE (0.35) for structural realism.
		// Real axes are thickest near the shaft, not the middle.
		float cx = 0.35f;
		float cy = 0.0f;
		float cz = center_thick;

		for (int i = 0; i < 10; i++) {
			// Calculate lighting normal for this facet
			setNormal(cx, cy, cz,
				v[i][0], v[i][1], 0.0,
				v[i + 1][0], v[i + 1][1], 0.0);

			glVertex3f(cx, cy, cz);      // Thick Cheek
			glVertex3f(v[i][0], v[i][1], 0.0); // Sharp Edge
			glVertex3f(v[i + 1][0], v[i + 1][1], 0.0);
		}

		// Close loop (Index 10 back to 0)
		setNormal(cx, cy, cz, v[10][0], v[10][1], 0.0, v[0][0], v[0][1], 0.0);
		glVertex3f(cx, cy, cz);
		glVertex3f(v[10][0], v[10][1], 0.0);
		glVertex3f(v[0][0], v[0][1], 0.0);
		glEnd();

		// --- B. BACK FACE (Mirrored) ---
		glBegin(GL_TRIANGLES);
		float bcz = -center_thick;

		for (int i = 0; i < 10; i++) {
			setNormal(cx, cy, bcz,
				v[i + 1][0], v[i + 1][1], 0.0,
				v[i][0], v[i][1], 0.0);

			glVertex3f(cx, cy, bcz);
			glVertex3f(v[i + 1][0], v[i + 1][1], 0.0);
			glVertex3f(v[i][0], v[i][1], 0.0);
		}
		// Close loop
		setNormal(cx, cy, bcz, v[0][0], v[0][1], 0.0, v[10][0], v[10][1], 0.0);
		glVertex3f(cx, cy, bcz);
		glVertex3f(v[0][0], v[0][1], 0.0);
		glVertex3f(v[10][0], v[10][1], 0.0);
		glEnd();

		glPopMatrix();
	}

	// Top Spike (Functional Cap)
	glPushMatrix();
	glTranslatef(0.0, 0.35, 0.0);
	glScalef(0.8, 0.4, 0.8);
	glutSolidSphere(0.25, 16, 16);
	glPopMatrix();

	glPopMatrix();

	gluDeleteQuadric(axeQuad);

	// Restore Lights
	glEnable(GL_COLOR_MATERIAL);

	glPopMatrix();
}

void drawCross() {
	// We will draw 4 arms radiating from the center.
	// We use a flattened 'Cone' (Cylinder with different radii) to create the flare.

	GLUquadric* crossQuad = gluNewQuadric();
	gluQuadricNormals(crossQuad, GLU_SMOOTH); // Smooth lighting on the curves

	// --- 1. The Center Gem (Ocean Blue) ---
	glPushMatrix();
	// Material: Ocean Blue (redefined here for safety)
	GLfloat ocean_amb[] = { 0.0f, 0.1f, 0.3f, 1.0f };
	GLfloat ocean_diff[] = { 0.0f, 0.6f, 0.9f, 1.0f };
	GLfloat ocean_spec[] = { 0.0f, 0.1f, 0.3f, 1.0f };
	GLfloat ocean_shine[] = { 100.0f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, ocean_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, ocean_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, ocean_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, ocean_shine);

	glScalef(1.0, 1.0, 0.5); // Flattened gem
	glutSolidSphere(0.09, 16, 16);
	glPopMatrix();


	// --- 2. The Gold Arms ---
	// Material: Heavy Gold
	GLfloat gold_diff[] = { 0.75f, 0.60f, 0.23f, 1.0f };
	GLfloat gold_spec[] = { 0.75f, 0.60f, 0.23f, 1.0f };
	GLfloat gold_shine[] = { 60.0f };

	glMaterialfv(GL_FRONT, GL_DIFFUSE, gold_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, gold_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, gold_shine);

	// Pearl Material (White)
	GLfloat pearl_diff[] = { 1.0f, 1.0f, 1.0f, 1.0f };

	// Draw 4 Arms
	for (int i = 0; i < 4; i++) {
		glPushMatrix();
		glRotatef(i * 90.0f, 0.0, 0.0, 1.0); // Rotate 0, 90, 180, 270

		// Move slightly away from center gem
		glTranslatef(0.0, 0.08, 0.0);

		// Draw The Arm (Flared Cylinder)
		glPushMatrix();
		glRotatef(-90, 1.0, 0.0, 0.0); // Point Up

		// Flatten it to make it plate-like, not a round trumpet
		glScalef(1.0, 0.3, 1.0);

		// Base Radius 0.03 (Narrow), Top Radius 0.12 (Wide), Height 0.25
		gluCylinder(crossQuad, 0.03, 0.12, 0.25, 20, 2);

		// Cap the end of the arm
		glTranslatef(0.0, 0.0, 0.25);
		gluDisk(crossQuad, 0.0, 0.12, 20, 1);
		glPopMatrix();

		// Draw Pearl at the tip of the arm
		glPushMatrix();
		glTranslatef(0.0, 0.25, 0.0); // Move to tip

		// Switch to Pearl Material
		glMaterialfv(GL_FRONT, GL_DIFFUSE, pearl_diff);
		glMaterialfv(GL_FRONT, GL_SPECULAR, pearl_diff);

		glutSolidSphere(0.04, 12, 12);

		// Restore Gold for next loop
		glMaterialfv(GL_FRONT, GL_DIFFUSE, gold_diff);
		glMaterialfv(GL_FRONT, GL_SPECULAR, gold_spec);
		glPopMatrix();

		glPopMatrix();
	}

	gluDeleteQuadric(crossQuad);
}

void drawImperialCrown() {
	glPushMatrix();

	glDisable(GL_COLOR_MATERIAL);
	glRotatef(sword_rotation_angle, 0.0f, 1.0f, 0.0f);

	// --- MATERIAL: Heavy Gold ---
	GLfloat gold_amb[] = { 0.4f, 0.3f, 0.1f, 1.0f };
	GLfloat gold_diff[] = { 0.75f, 0.60f, 0.23f, 1.0f };
	GLfloat gold_spec[] = { 0.75f, 0.60f, 0.23f, 1.0f };
	GLfloat gold_shine[] = { 60.0f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, gold_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, gold_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, gold_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, gold_shine);

	GLUquadric* crownQuad = gluNewQuadric();
	gluQuadricNormals(crownQuad, GLU_SMOOTH);


	// --- 1. The Hollow Circlet ---
	glPushMatrix();

	// Bottom Rim
	glPushMatrix();
	glRotatef(-90, 1.0, 0.0, 0.0);
	glutSolidTorus(0.04, 0.36, 16, 32);
	glPopMatrix();

	// The Band (Cylinder)
	glPushMatrix();
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(crownQuad, 0.36, 0.38, 0.25, 32, 5);
	glPopMatrix();

	// Top Rim
	glPushMatrix();
	glTranslatef(0.0, 0.25, 0.0);
	glRotatef(-90, 1.0, 0.0, 0.0);
	glutSolidTorus(0.03, 0.38, 16, 32);
	glPopMatrix();

	glPopMatrix();


	// --- 2. The Arches (Clipped) ---
	glPushMatrix();
	GLdouble clip_plane[] = { 0.0, 1.0, 0.0, -0.25 };
	glClipPlane(GL_CLIP_PLANE0, clip_plane);
	glEnable(GL_CLIP_PLANE0);

	// Arch 1
	glPushMatrix();
	glTranslatef(0.0, 0.25, 0.0);
	glScalef(0.38, 0.5, 0.38);
	glutSolidTorus(0.06, 1.0, 16, 40);
	glPopMatrix();

	// Arch 2
	glPushMatrix();
	glTranslatef(0.0, 0.25, 0.0);
	glRotatef(90, 0.0, 1.0, 0.0);
	glScalef(0.38, 0.5, 0.38);
	glutSolidTorus(0.06, 1.0, 16, 40);
	glPopMatrix();

	glDisable(GL_CLIP_PLANE0);
	glPopMatrix();


	// --- 3. The Monde & New Stylish Cross ---
	glPushMatrix();
	glTranslatef(0.0, 0.85, 0.0); // Top center

	// The Monde (Globe)
	glutSolidSphere(0.12, 16, 16);

	// tylish Cross
	glPushMatrix();
	glTranslatef(0.0, 0.16, 0.0); // Move up to sit on globe
	// No scaling needed, the helper function draws it at correct size
	drawCross();
	glPopMatrix();

	glPopMatrix();


	//Shiny Ocean Blue
	GLfloat ocean_amb[] = { 0.0f, 0.1f, 0.3f, 1.0f };   // Deep blue ambient
	GLfloat ocean_diff[] = { 0.0f, 0.6f, 0.9f, 1.0f };  // Cyan/Blue diffuse
	GLfloat ocean_spec[] = { 0.0f, 0.6f, 0.9f, 1.0f };  // White/Blue shine
	GLfloat ocean_shine[] = { 100.0f };                 // Very shiny

	glMaterialfv(GL_FRONT, GL_AMBIENT, ocean_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, ocean_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, ocean_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, ocean_shine);

	for (int i = 0; i < 8; i++) {
		glPushMatrix();
		float angle = i * 45.0f;
		glRotatef(angle, 0.0, 1.0, 0.0);
		glTranslatef(0.0, 0.12, 0.36); // Position on band

		// Shape: Oval Cut
		glScalef(1.0, 1.4, 0.5);
		glutSolidSphere(0.06, 16, 16); // Higher poly count for shine
		glPopMatrix();
	}


	// Cleanup
	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat default_shine[] = { 50.0f };
	glMaterialfv(GL_FRONT, GL_SHININESS, default_shine);
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);
	gluDeleteQuadric(crownQuad);

	glEnable(GL_COLOR_MATERIAL);
	glPopMatrix();
}

void drawAncientLamp() {
	glPushMatrix();

	glDisable(GL_COLOR_MATERIAL);
	glRotatef(sword_rotation_angle, 0.0f, 1.0f, 0.0f);

	// Ancient Brass/Bronze
	GLfloat brass_amb[] = { 0.25f, 0.15f, 0.1f, 1.0f };
	GLfloat brass_diff[] = { 0.6f, 0.4f, 0.2f, 1.0f };
	GLfloat brass_spec[] = { 0.8f, 0.7f, 0.5f, 1.0f };
	GLfloat brass_shine[] = { 40.0f };

	glMaterialfv(GL_FRONT, GL_AMBIENT, brass_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, brass_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, brass_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, brass_shine);

	GLUquadric* lampQuad = gluNewQuadric();
	gluQuadricNormals(lampQuad, GLU_SMOOTH);


	// --- 1. The Main Body (The Bowl) ---
	glPushMatrix();
	glScalef(1.0, 0.55, 1.0);
	glutSolidSphere(0.45, 32, 32); // Slightly larger to hold the spout connection
	glPopMatrix();


	// --- 2. The Decorative Base ---
	glPushMatrix();
	glTranslatef(0.0, -0.25, 0.0);
	glRotatef(-90, 1.0, 0.0, 0.0);
	gluCylinder(lampQuad, 0.25, 0.1, 0.15, 20, 2);
	gluDisk(lampQuad, 0.0, 0.25, 20, 1);
	glPopMatrix();


	// --- 3. The Decorative Lid ---
	glPushMatrix();
	glTranslatef(0.0, 0.2, 0.0);
	glRotatef(-90, 1.0, 0.0, 0.0);
	glutSolidTorus(0.03, 0.22, 12, 24);
	glTranslatef(0.0, 0.0, 0.05);
	gluCylinder(lampQuad, 0.2, 0.0, 0.25, 20, 2);
	glPopMatrix();


	// The Spout & Flame
	glPushMatrix();

	// Move to front-right of the bowl
	glTranslatef(0.35, 0.15, 0.0);

	//Angle up (45 deg) and point forward (90 deg Y)
	glRotatef(45, 0.0, 0.0, 1.0);
	glRotatef(90, 0.0, 1.0, 0.0);

	// A. The Connector Collar (Fixes the gap!)
	// This ring covers the seam where the cylinder enters the sphere.
	glutSolidTorus(0.04, 0.14, 12, 20);

	// B. The Spout Tube
	// Base radius 0.14, Tip radius 0.07, Length 0.6
	gluCylinder(lampQuad, 0.14, 0.07, 0.6, 20, 2);

	// C. The Spout Tip Ring
	glPushMatrix();
	glTranslatef(0.0, 0.0, 0.6); // Move to end of spout
	glutSolidTorus(0.02, 0.07, 10, 20);
	glPopMatrix();


	// draw the flame exactly at the tip (Z = 0.65) inside this coordinate system.
	glPushMatrix();
	glTranslatef(0.0, 0.0, 0.65); // Just past the tip ring

	// Orient flame upwards (Global Y)
	// Since we are rotated 45 deg Z and 90 deg Y, we need to undo that rotation
	// Or just align it visually. A simple rotation works best here:
	glRotatef(-90, 0.0, 1.0, 0.0); // Undo Y
	glRotatef(-45, 0.0, 0.0, 1.0); // Undo Z tilt so flame points straight up
	glRotatef(-90, 1.0, 0.0, 0.0); // Cylinder/Cone default is Z, rotate to Y

	// Enable Glow
	GLfloat flame_col[] = { 1.0f, 0.5f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_EMISSION, flame_col);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, flame_col);

	// Flicker
	float flicker = 1.0f + 0.2f * sin(vase_rotation_angle * 0.2f);
	glScalef(0.7f * flicker, 0.7f * flicker, 1.1f * flicker); // Stretch height

	// Flame Geometry
	glutSolidCone(0.08, 0.35, 10, 5); // Core
	glutSolidSphere(0.08, 10, 10);    // Base

	// Reset Material
	GLfloat no_emit[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_EMISSION, no_emit);
	glPopMatrix(); // End Flame

	glPopMatrix(); // End Spout Group


	// --- 6. The Handle ---
	glPushMatrix();
	glTranslatef(-0.42, 0.2, 0.0); // Move deeper into back
	glRotatef(45, 0.0, 0.0, 1.0);

	// Main Loop
	glutSolidTorus(0.04, 0.18, 12, 24);

	// Connector decor
	glTranslatef(0.18, 0.0, 0.0);
	glutSolidSphere(0.08, 12, 12);
	glPopMatrix();


	// Cleanup
	gluDeleteQuadric(lampQuad);

	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);

	glEnable(GL_COLOR_MATERIAL);
	

	glPopMatrix();
}


void drawProtectiveBarrier() {
	glPushMatrix();

	glDisable(GL_COLOR_MATERIAL);

	// --- MATERIAL 1: Polished Silver (Posts) ---
	// Changed from Gold to Silver for better contrast against the brown pedestal
	GLfloat silver_amb[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat silver_diff[] = { 0.9f, 0.9f, 0.9f, 1.0f }; // Bright white/grey
	GLfloat silver_spec[] = { 0.9f, 0.9f, 0.95f, 1.0f }; // Shiny
	GLfloat silver_shine[] = { 90.0f };

	// --- MATERIAL 2: Bright Velvet Red (Ropes) ---
	GLfloat rope_diff[] = { 0.0f, 0.0f, 0.1f, 1.0f }; // Brighter Red
	GLfloat rope_spec[] = { 0.1f, 0.1f, 0.1f, 1.0f };

	GLUquadric* barrierQuad = gluNewQuadric();
	gluQuadricNormals(barrierQuad, GLU_SMOOTH);

	// --- DIMENSIONS (Increased) ---
	float dist = 1.5f;   // Distance from center (Total width = 3.0)
	float height = 1.3f; // Taller posts

	// --- Draw 4 Posts ---
	glMaterialfv(GL_FRONT, GL_AMBIENT, silver_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, silver_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, silver_spec);
	glMaterialfv(GL_FRONT, GL_SHININESS, silver_shine);

	for (int i = 0; i < 4; i++) {
		glPushMatrix();
		glRotatef(i * 90.0f, 0.0, 1.0, 0.0);
		glTranslatef(dist, 0.1, dist);

		// 1. Base Disk (Silver)
		glPushMatrix();
		glRotatef(-90, 1.0, 0.0, 0.0);
		gluDisk(barrierQuad, 0.0, 0.25, 20, 1); // Wider base (0.25)
		glPopMatrix();

		// 2. Post Cylinder
		glPushMatrix();
		glRotatef(-90, 1.0, 0.0, 0.0);
		gluCylinder(barrierQuad, 0.06, 0.06, height, 16, 2); // Thicker post
		glPopMatrix();

		// 3. Top Sphere (Knob)
		glPushMatrix();
		glTranslatef(0.0, height, 0.0);
		glutSolidSphere(0.1, 16, 16); // Larger knob
		glPopMatrix();

		glPopMatrix();
	}

	// --- Draw 4 Ropes ---
	glMaterialfv(GL_FRONT, GL_DIFFUSE, rope_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, rope_spec);

	for (int i = 0; i < 4; i++) {
		glPushMatrix();
		glRotatef(i * 90.0f, 0.0, 1.0, 0.0);

		// Start at one post
		glTranslatef(dist, height * 0.85f, dist);

		// Rotate to point to the next post
		glRotatef(180, 0.0, 1.0, 0.0);

		// Draw Rope
		gluCylinder(barrierQuad, 0.04, 0.04, dist * 2.0f, 12, 4); // Thicker rope
		

		glPopMatrix();
	}

	gluDeleteQuadric(barrierQuad);

	// Reset Material
	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);

	glEnable(GL_COLOR_MATERIAL);
	glPopMatrix();
}


void drawRedCarpet() {
	glPushMatrix();

	
	glDisable(GL_TEXTURE_2D);
	glDisable(GL_COLOR_MATERIAL); // Use explicit materials for control

	// Lift slightly off the floor (Y=0.02) to prevent flickering
	glTranslatef(0.0, 0.02, 0.0);

	// Deep Royal Red Material
	GLfloat carpet_amb[] = { 0.4f, 0.05f, 0.05f, 1.0f }; // Higher ambient for visibility
	GLfloat carpet_diff[] = { 0.8f, 0.1f, 0.1f, 1.0f };   // Bright red diffuse
	GLfloat carpet_spec[] = { 0.1f, 0.1f, 0.1f, 1.0f };   // Low shine (Matte fabric)

	glMaterialfv(GL_FRONT, GL_AMBIENT, carpet_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, carpet_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, carpet_spec);
	glMaterialf(GL_FRONT, GL_SHININESS, 10.0f);

	glBegin(GL_QUADS);
	glNormal3f(0.0, 1.0, 0.0);
	
	glVertex3f(-2.0, 0.0, 10.0);
	glVertex3f(2.0, 0.0, 10.0);
	glVertex3f(2.0, 0.0, -55.0);
	glVertex3f(-2.0, 0.0, -55.0);
	glEnd();


	// --- 2. The Gold Edge Trim (Borders) ---
	GLfloat gold_amb[] = { 0.3f, 0.25f, 0.1f, 1.0f };
	GLfloat gold_diff[] = { 0.8f, 0.7f, 0.2f, 1.0f };
	GLfloat gold_spec[] = { 0.9f, 0.9f, 0.5f, 1.0f }; // Shiny gold thread

	glMaterialfv(GL_FRONT, GL_AMBIENT, gold_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, gold_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, gold_spec);
	glMaterialf(GL_FRONT, GL_SHININESS, 60.0f);

	// Left Border
	glBegin(GL_QUADS);
	glVertex3f(-2.2, 0.005, 10.0);
	glVertex3f(-2.0, 0.005, 10.0);
	glVertex3f(-2.0, 0.005, -55.0);
	glVertex3f(-2.2, 0.005, -55.0);
	glEnd();

	// Right Border
	glBegin(GL_QUADS);
	glVertex3f(2.0, 0.005, 10.0);
	glVertex3f(2.2, 0.005, 10.0);
	glVertex3f(2.2, 0.005, -55.0);
	glVertex3f(2.0, 0.005, -55.0);
	glEnd();


	

	
	GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, default_mat);
	glEnable(GL_COLOR_MATERIAL);

	glPopMatrix();
}

void drawAncientDoor() {
	glPushMatrix();

	// --- SETUP STATE ---
	glEnable(GL_NORMALIZE); // Critical for lighting on scaled objects
	glDisable(GL_COLOR_MATERIAL); // Ignore glColor, use glMaterial
	glDisable(GL_TEXTURE_2D); // Ensure NO textures are used on the door

	// Align with the hole in the back wall (Z = -30.0)
	glTranslatef(0.0, 0.0, -30.0);

	// --- 1. THE STONE FRAME (Architrave) ---
	// Material: Dark Grey Stone (Matte)
	GLfloat stone_amb[] = { 0.2f, 0.2f, 0.2f, 1.0f };
	GLfloat stone_diff[] = { 0.4f, 0.4f, 0.45f, 1.0f };
	GLfloat stone_spec[] = { 0.0f, 0.0f, 0.0f, 1.0f };
	glMaterialfv(GL_FRONT, GL_AMBIENT, stone_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, stone_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, stone_spec);
	glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);

	// Top Header
	glPushMatrix();
	glTranslatef(0.0, 4.2, 0.0);
	glScalef(4.6, 0.4, 0.8);
	glutSolidCube(1.0);
	glPopMatrix();

	// Side Columns
	// Left
	glPushMatrix();
	glTranslatef(-2.2, 2.0, 0.0);
	glScalef(0.4, 4.4, 0.8);
	glutSolidCube(1.0);
	glPopMatrix();
	// Right
	glPushMatrix();
	glTranslatef(2.2, 2.0, 0.0);
	glScalef(0.4, 4.4, 0.8);
	glutSolidCube(1.0);
	glPopMatrix();

	// [REMOVED] Middle "Doorstop" Pole Code deleted here.


	// --- 2. THE MOVING GOLDEN DOORS ---

	// Material: Polished Gold
	GLfloat gold_amb[] = { 0.25f, 0.2f, 0.07f, 1.0f };
	GLfloat gold_diff[] = { 0.75f, 0.6f, 0.23f, 1.0f };
	GLfloat gold_spec[] = { 0.63f, 0.56f, 0.37f, 1.0f };
	GLfloat gold_shine[] = { 51.2f };

	// Material: Dark Iron (For Hinges/Handles contrast)
	GLfloat iron_diff[] = { 0.2f, 0.2f, 0.25f, 1.0f };
	GLfloat iron_spec[] = { 0.6f, 0.6f, 0.7f, 1.0f };


	// --- LEFT DOOR ---
	glPushMatrix();
	glTranslatef(-2.0, 0.0, 0.0); // Hinge Point
	glRotatef(door_angle, 0.0, 1.0, 0.0); // Open Animation

	// A. Main Gold Panel
	glMaterialfv(GL_FRONT, GL_AMBIENT, gold_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, gold_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, gold_spec);
	glMaterialf(GL_FRONT, GL_SHININESS, gold_shine[0]);

	glPushMatrix();
	glTranslatef(1.0, 2.0, 0.0);
	// Increased width slightly (2.0 -> 2.05) to close the gap since pole is gone
	glScalef(2.05, 4.0, 0.15);
	glutSolidCube(1.0);
	glPopMatrix();

	// B. Iron Decor (Hinges/Handles)
	glMaterialfv(GL_FRONT, GL_DIFFUSE, iron_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, iron_spec);
	glMaterialf(GL_FRONT, GL_SHININESS, 30.0f);

	// Top Hinge
	glPushMatrix();
	glTranslatef(0.8, 3.2, 0.08);
	glScalef(1.4, 0.15, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();
	// Top Hinge Stud
	glPushMatrix();
	glTranslatef(1.4, 3.2, 0.1);
	glutSolidSphere(0.06, 8, 8);
	glPopMatrix();

	// Bottom Hinge
	glPushMatrix();
	glTranslatef(0.8, 0.8, 0.08);
	glScalef(1.4, 0.15, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();
	// Stud
	glPushMatrix();
	glTranslatef(1.4, 0.8, 0.1);
	glutSolidSphere(0.06, 8, 8);
	glPopMatrix();

	// C. Handle
	glPushMatrix();
	glTranslatef(1.6, 1.8, 0.08);
	// Backplate
	glPushMatrix();
	glScalef(0.2, 0.4, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();
	// Ring
	glTranslatef(0.0, -0.1, 0.05);
	glutSolidTorus(0.04, 0.12, 8, 16);
	glPopMatrix();

	glPopMatrix(); // End Left Door


	// --- RIGHT DOOR ---
	glPushMatrix();
	glTranslatef(2.0, 0.0, 0.0); // Hinge Point
	glRotatef(-door_angle, 0.0, 1.0, 0.0); // Open Animation (Negative)

	// A. Main Gold Panel
	glMaterialfv(GL_FRONT, GL_AMBIENT, gold_amb);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, gold_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, gold_spec);
	glMaterialf(GL_FRONT, GL_SHININESS, gold_shine[0]);

	glPushMatrix();
	glTranslatef(-1.0, 2.0, 0.0);
	glScalef(2.05, 4.0, 0.15); // Width 2.05 overlap
	glutSolidCube(1.0);
	glPopMatrix();

	// B. Iron Decor
	glMaterialfv(GL_FRONT, GL_DIFFUSE, iron_diff);
	glMaterialfv(GL_FRONT, GL_SPECULAR, iron_spec);

	// Top Hinge
	glPushMatrix();
	glTranslatef(-0.8, 3.2, 0.08);
	glScalef(1.4, 0.15, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();
	// Stud
	glPushMatrix();
	glTranslatef(-1.4, 3.2, 0.1);
	glutSolidSphere(0.06, 8, 8);
	glPopMatrix();

	// Bottom Hinge
	glPushMatrix();
	glTranslatef(-0.8, 0.8, 0.08);
	glScalef(1.4, 0.15, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();
	// Stud
	glPushMatrix();
	glTranslatef(-1.4, 0.8, 0.1);
	glutSolidSphere(0.06, 8, 8);
	glPopMatrix();

	// C. Handle
	glPushMatrix();
	glTranslatef(-1.6, 1.8, 0.08);
	// Backplate
	glPushMatrix();
	glScalef(0.2, 0.4, 0.05);
	glutSolidCube(1.0);
	glPopMatrix();
	// Ring
	glTranslatef(0.0, -0.1, 0.05);
	glutSolidTorus(0.04, 0.12, 8, 16);
	glPopMatrix();

	glPopMatrix(); // End Right Door

	// --- RESTORE STATE ---
	glDisable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);
	glPopMatrix();
}

void drawLightSource() {
	glPushMatrix();
	// Move to the same position as the light
	glTranslatef(0.0f, 1.5f, 0.0f);

	// Disable lighting for the marker itself so it appears to glow
	glDisable(GL_LIGHTING);
	glColor3f(1.0f, 0.0f, 0.0f); // A bright yellowish color
	glutSolidSphere(0.05, 16, 16); // Draw a very small sphere
	glEnable(GL_LIGHTING); // Re-enable lighting for other objects

	glPopMatrix();
}

void camera() {
	// --- THIS ENTIRE FUNCTION IS REWORKED FOR A MORE STANDARD FPS-STYLE CAMERA ---
	glRotatef(cam_rotx, 1.0f, 0.0f, 0.0f); // Pitch
	glRotatef(cam_roty, 0.0f, 1.0f, 0.0f); // Yaw
	glRotatef(cam_rotz, 0.0f, 0.0f, 1.0f); // Roll
	glTranslatef(-cam_posx, -cam_posy, -cam_posz); // Translate the world
}

void keyboard(unsigned char key, int x, int y) {
	// --- MODIFIED: Camera movement logic to be relative to camera's rotation ---
	float angle_y_rad = cam_roty * 3.14159 / 180.0f; // Convert yaw to radians

	switch (key) {
	case 'w':
		cam_posx += sin(angle_y_rad) * move_step;
		cam_posz -= cos(angle_y_rad) * move_step;
		break;
	case 's':
		cam_posx -= sin(angle_y_rad) * move_step;
		cam_posz += cos(angle_y_rad) * move_step;
		break;
	case 'a':
		cam_posx -= cos(angle_y_rad) * move_step;
		cam_posz -= sin(angle_y_rad) * move_step;
		break;
	case 'd':
		cam_posx += cos(angle_y_rad) * move_step;
		cam_posz += sin(angle_y_rad) * move_step;
		break;
	case 'q': cam_posy += move_step; break;
	case 'e': cam_posy -= move_step; break;
	case 'o':
	case 'O':isDoorOpen = !isDoorOpen;break;
	case 27: exit(0); // ESC key to quit
	}
	glutPostRedisplay();
}

void keyboardSpecial(int key, int x, int y) {
	int mod = glutGetModifiers(); // Get current modifier key (e.g., Shift, Ctrl)

	switch (key) {
	case GLUT_KEY_LEFT:
		if (mod == GLUT_ACTIVE_SHIFT)
			cam_rotz += rot_step; // Rotate around Z axis (Roll)
		else
			cam_roty -= rot_step; // Rotate around Y axis (Yaw)
		break;
	case GLUT_KEY_RIGHT:
		if (mod == GLUT_ACTIVE_SHIFT)
			cam_rotz -= rot_step;
		else
			cam_roty += rot_step;
		break;
	case GLUT_KEY_UP:
		cam_rotx -= rot_step; // Rotate around X axis (Pitch)
		break;
	case GLUT_KEY_DOWN:
		cam_rotx += rot_step;
		break;
	}
	glutPostRedisplay();
}

void display() {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLoadIdentity(); 

	// Set up the camera BEFORE drawing anything 
	// The original gluLookAt setup is fine, but a direct transformation camera is often easier to control.
	// We'll place the camera at its starting position.
	gluLookAt(ex, ey, ez, cx, cy, cz, upx, upy, upz);

	// Apply user-controlled camera movements (rotation and translation)
	camera();

	// --- DRAW SKY DOME  ---
	glPushMatrix();
	glTranslatef(0.0, 0.0, 0.0);
	drawSkyDome(80.0);
	glPopMatrix();

	glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
	glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);
	glLightfv(GL_LIGHT2, GL_POSITION, light2_pos);
	glLightfv(GL_LIGHT3, GL_POSITION, light3_pos);


	
	drawRoom();

	drawRedCarpet();

	drawAncientDoor();

	glPushMatrix();

	glTranslatef(7.0, 0.0, -6.0);
	drawSword();
	drawPedestal();
	drawProtectiveBarrier();
	drawLightSource();

	glPopMatrix();

	//draw Sculpture
	glPushMatrix();

	glTranslatef(7.0, 0.0, 0.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();
	drawSculpture();

	glPopMatrix();


	glPushMatrix();

	glTranslatef(7.0, 0.0, -12.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();
	drawShield();

	glPopMatrix();

	//Totem pole


	glPushMatrix();

	glTranslatef(7.0, 0.0, -18.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();
	drawChalice();

	glPopMatrix();

	
	// --- Draw Fire Pit ---
	glPushMatrix();

	glTranslatef(-7.0, 0.0, -6.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();
	drawFirePit();



	GLfloat fire_light_pos[] = { 0.0f, 5.0f, 0.0f, 1.0f }; // Right above the pit

	float flicker_intensity = 0.8f + 0.2f * sin(vase_rotation_angle * 0.2f);
	GLfloat fire_diffuse[] = { flicker_intensity, flicker_intensity * 0.6f, 0.2f, 1.0f }; // Warm color

	glLightfv(GL_LIGHT2, GL_POSITION, fire_light_pos);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, fire_diffuse);

	glPopMatrix();



	// --- Draw Viking Axe ---
	glPushMatrix();
	
	glTranslatef(-7.0, 0.0, 0.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();
	
	glTranslatef(0.0, 2.0, 0.0);

	// Rotate to stand upright and face viewer
	glRotatef(vase_rotation_angle, 0.3f, 1.0f, 0.0f); // Spin animation

	drawVikingAxe();


	glPopMatrix();


	//Draw Crown
	glPushMatrix();


	glTranslatef(-7.0, 0.0, -12.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();

	glTranslatef(0.0, 2.0, 0.0);
	drawImperialCrown();

	glPopMatrix();

	//Draw Ancient Lamp
	glPushMatrix();

	glTranslatef(-7.0, 0.0, -18.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();

	glTranslatef(0.0, 2.0, 0.0);
	drawAncientLamp();

	glPopMatrix();


	//draw science room

	glPushMatrix();

	glTranslatef(0.0, 0.0, -30.0);
	drawScienceRoom(textureFloor, textureWall);

	glPopMatrix();

	//DNA sculpture
	glPushMatrix();

	glTranslatef(-7.0, 0.0, -38.0);
	drawPedestal();
	drawLightSource();
	drawProtectiveBarrier();

	glTranslatef(0.0, 2.0, 0.0);
	glRotatef(vase_rotation_angle, 0.0f, 1.0f, 0.0f);
	drawDNAHelix();

	glPopMatrix();

	//Atom model
	glPushMatrix();
	glTranslatef(-7.0, 0.0, -44.0);
	drawPedestal();
	drawProtectiveBarrier();
	drawLightSource();

	glTranslatef(0.0, 3.0, 0.0); 
	glRotatef(vase_rotation_angle, 0.0f, 1.0f, 0.0f);
	drawAtomModel();

	glPopMatrix();

	//GIANT NEWTON'S CRADLE
	glPushMatrix();
	glTranslatef(7.0, 0.0, -38.0);

	drawPedestal();
	drawProtectiveBarrier();
	drawLightSource();

	
	glTranslatef(0.0, 2.0, 0.0);
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
	drawNewtonsCradle();

	glPopMatrix();

	// Draw Tesla coil
	glPushMatrix();
	glTranslatef(7.0, 0.0, -44.0);

	drawPedestal();
	drawProtectiveBarrier();
	drawLightSource();
	
	glTranslatef(0.0, 2.0, 0.0); 
	glScalef(0.8, 0.8, 0.8);
	glRotatef(vase_rotation_angle, 0.0f, 1.0f, 0.0f);
	drawTeslaCoil(textureCoil);

	glPopMatrix();

	


    // --- HOLOGRAPHIC STATION ---
    glPushMatrix();
    
    glTranslatef(0.0, 0.0, -60.0);

 
	drawPedestal();
	drawProtectiveBarrier();
	drawLightSource();

    glTranslatef(0.0, 1.5, 0.0); 
	glScalef(0.5, 0.5, 0.5);
    drawHoloSolarSystem();

    glPopMatrix();

	
	

	// --- Draw the 2D overlay last ---
	displayLabel();

	glutSwapBuffers();
}


void reshape(int w, int h) {
	win_width = w; // --- NEW: Update global width and height for the label
	win_height = h;
	glViewport(0, 0, w, h);

	GLfloat aspect_ratio = (h == 0) ? 1.0f : (GLfloat)w / (GLfloat)h;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	gluPerspective(fovy, aspect_ratio, z_near, z_far);
	glMatrixMode(GL_MODELVIEW);
}

void update(int value) {

	vase_rotation_angle += 1.0f;
	sword_rotation_angle += 1.0f;

	if (vase_rotation_angle > 10000.0f) {

		vase_rotation_angle -= 10000.0f;
	}

	if (sword_rotation_angle > 360.0f) {

		sword_rotation_angle -= 360.0f;
	}

	// Door Animation
	if (isDoorOpen && door_angle < 90.0f) {
		door_angle += door_speed;
	}
	else if (!isDoorOpen && door_angle > 0.0f) {
		door_angle -= door_speed;
	}

	glutPostRedisplay();

	glutTimerFunc(16, update, 0);
}

void init() {
	glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
	glClearDepth(1);
	glEnable(GL_DEPTH_TEST);
	glShadeModel(GL_SMOOTH);

	// Basic Lighting Setup 
	glEnable(GL_LIGHTING);
	//glEnable(GL_LIGHT0); 

	// Define light properties

	GLfloat ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f }; // Make ambient darker
	GLfloat diffuse[] = { 0.4f, 0.4f, 0.4f, 1.0f }; // Make diffuse WEAKER
	GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };


	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
	glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
	


	glEnable(GL_LIGHT1);

	GLfloat diffuse_spot[] = { 1.0f, 0.9f, 0.7f, 1.0f }; 
	GLfloat specular_spot[] = { 1.0f, 0.95f, 0.8f, 1.0f };
	GLfloat spot_direction[] = { 0.0f,1.0f,-1.0f };

	glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse_spot);
	glLightfv(GL_LIGHT1, GL_SPECULAR, specular_spot);
	glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, spot_direction);
	glLightfv(GL_LIGHT1, GL_POSITION, light1_pos);


	// Define the spotlight's cone shape
	// GL_SPOT_CUTOFF is the angle of the cone (e.g., 45 degrees)
	glLightf(GL_LIGHT1, GL_SPOT_CUTOFF, 45.0f);
	// GL_SPOT_EXPONENT controls the concentration of the light in the center. Higher is sharper.
	glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 5.0f);


	glEnable(GL_LIGHT2);

	GLfloat spot_direction2[] = { 0.0f,1.0f,0.0f };

	glLightfv(GL_LIGHT2, GL_DIFFUSE, diffuse_spot);
	glLightfv(GL_LIGHT2, GL_SPECULAR, specular_spot);
	glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spot_direction2);
	glLightfv(GL_LIGHT2, GL_POSITION, light2_pos);
	glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, 45.0f);
	glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, 5.0f);

	glEnable(GL_LIGHT3);

	GLfloat warm_diffuse[] = { 1.0f, 0.9f, 0.7f, 1.0f };
	GLfloat warm_specular[] = { 1.0f, 0.95f, 0.8f, 1.0f };
	GLfloat warm_ambient[] = { 0.2f, 0.18f, 0.14f, 1.0f };

	glLightfv(GL_LIGHT3, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT3, GL_SPECULAR, specular);
	glLightfv(GL_LIGHT3, GL_AMBIENT, ambient);


	loadTexture1();
	loadTextureFloor();
	loadTextureWall();
	loadTextureHilt();
	loadTextureShield();
	loadTextureAxe();
	loadTextureCoil();

	//texSun, texMercury, texVenus, texEarth, texMars, texJupiter, texSaturn, texUranus, texNeptune

	SunTexture();
	MercuryTexture();
	VenusTexture();
	EarthTexture();
	MarsTexture();
	JupiterTexture();
	SaturnTexture();
	UranusTexture();
	NeptuneTexture();
	SkyTexture();

	glEnable(GL_COLOR_MATERIAL);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

}



int main(int argc, char** argv) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_RGBA);

	glutInitWindowPosition(win_posx, win_posy);
	glutInitWindowSize(win_width, win_height);
	glutCreateWindow("3D Scene with Colors and Lighting");

	glutDisplayFunc(display);
	glutReshapeFunc(reshape);

	glutSpecialFunc(keyboardSpecial);
	glutKeyboardFunc(keyboard);

	init();

	glutTimerFunc(16, update, 0);

	glutMainLoop();

	return 0;
}