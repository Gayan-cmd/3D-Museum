#include "ScienceRoom.h"
#include <stdio.h>
#include <math.h>



void drawScienceRoom(GLuint textureFloor, GLuint textureWall) {
    glPushMatrix();

    // Enable textures for this room
    glEnable(GL_TEXTURE_2D);

    // --- 1. FLOOR ---
    glBindTexture(GL_TEXTURE_2D, textureFloor);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0, 1.0, 0.0);

    // Adjusted texture coordinates for scale
    glTexCoord2f(0.0f, 5.0f); glVertex3f(-10.0, 0.0, 0.0);
    glTexCoord2f(5.0f, 5.0f); glVertex3f(10.0, 0.0, 0.0);
    glTexCoord2f(5.0f, 0.0f); glVertex3f(10.0, 0.0, -40.0);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0, 0.0, -40.0);
    glEnd();

    // --- 2. WALLS ---
    glBindTexture(GL_TEXTURE_2D, textureWall);

    // Left Wall
    glBegin(GL_QUADS);
    glNormal3f(1.0, 0.0, 0.0);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0, 0.0, -40.0);
    glTexCoord2f(2.0f, 0.0f); glVertex3f(-10.0, 0.0, 0.0);
    glTexCoord2f(2.0f, 1.0f); glVertex3f(-10.0, 10.0, 0.0);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-10.0, 10.0, -40.0);
    glEnd();

    // Right Wall
    glBegin(GL_QUADS);
    glNormal3f(-1.0, 0.0, 0.0);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(10.0, 0.0, 0.0);
    glTexCoord2f(2.0f, 0.0f); glVertex3f(10.0, 0.0, -40.0);
    glTexCoord2f(2.0f, 1.0f); glVertex3f(10.0, 10.0, -40.0);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(10.0, 10.0, 0.0);
    glEnd();

    // Back Wall (Far end of Science Room)
    glBegin(GL_QUADS);
    glNormal3f(0.0, 0.0, 1.0);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-10.0, 0.0, -40.0);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(10.0, 0.0, -40.0);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(10.0, 10.0, -40.0);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-10.0, 10.0, -40.0);
    glEnd();


    // --- 3. ROOF FRAME (OPEN SKYLIGHT) ---
    // Replaces the solid ceiling with metal beams

    glDisable(GL_TEXTURE_2D);// Turn off texture for the beams

    glDisable(GL_COLOR_MATERIAL);

    // Set Material: Dark Grey Metal
    GLfloat frame_diff[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat frame_spec[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, frame_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, frame_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 30.0f);

    glLineWidth(2.0f); // Thick beams

    glBegin(GL_LINES);

    // A. Central Beam (Running length of room 0 to -40)
    glVertex3f(0.0, 10.0, 0.0);
    glVertex3f(0.0, 10.0, -40.0);

    // B. Cross Beams (Widthwise)
    // Loop from -40 to 0, drawing a beam every 5 units
    for (float z = -40.0; z <= 0.0; z += 5.0) {
        glVertex3f(-10.0, 10.0, z);
        glVertex3f(10.0, 10.0, z);
    }

    // C. Side Rails (Top of the walls)
    // Left Rail
    glVertex3f(-10.0, 10.0, 0.0);
    glVertex3f(-10.0, 10.0, -40.0);

    // Right Rail
    glVertex3f(10.0, 10.0, 0.0);
    glVertex3f(10.0, 10.0, -40.0);

    glEnd();


    // Restore default white material for other objects
    GLfloat default_mat[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat default_spec[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, default_mat);
    glMaterialfv(GL_FRONT, GL_SPECULAR, default_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 0.0f);

    glEnable(GL_COLOR_MATERIAL);
    glPopMatrix();
}


void drawDNAHelix() {
    glPushMatrix();

    glDisable(GL_COLOR_MATERIAL);

    // --- MATERIAL: Shiny Plastic/Scientific Model ---
    GLfloat plastic_spec[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    GLfloat plastic_shine[] = { 30.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, plastic_spec);
    glMaterialfv(GL_FRONT, GL_SHININESS, plastic_shine);

    GLUquadric* dnaQuad = gluNewQuadric();
    gluQuadricNormals(dnaQuad, GLU_SMOOTH);

    // DNA Parameters
    int num_layers = 30;       // Height of the helix
    float layer_height = 0.15f;// Distance between rungs
    float radius = 0.5f;       // Width of the helix
    float twist = 15.0f;       // Rotation per layer (degrees)

    // Center the helix

    for (int i = 0; i < num_layers; i++) {
        glPushMatrix();

        // 1. Position this layer
        float current_y = (float)i * layer_height;
        float current_angle = (float)i * twist;

        glTranslatef(0.0f, current_y, 0.0f);    // Move up
        glRotatef(current_angle, 0.0f, 1.0f, 0.0f); // Rotate around center

        // --- 2. Draw The Rung (Base Pair) ---
        // Cylinder connecting left and right backbones
        glPushMatrix();
        glRotatef(90, 0.0, 1.0, 0.0); // Rotate to run along X axis
        glTranslatef(0.0, 0.0, -radius); // Center it

        // Color Logic: Alternate between base pairs (Red-Blue vs Green-Yellow)
        if (i % 2 == 0) {
            glColor3f(0.2f, 0.8f, 0.2f); // green
        }
        else if (i == 3 || i == 7 || i == 13 || i == 17 || i == 23) {
            glColor3f(0.2f, 0.2f, 0.8f); // blue
        }
        else {
            glColor3f(0.8f, 0.2f, 0.2f); // Red
        }

        // Use glColorMaterial for these simple colors or set materials manually
        glEnable(GL_COLOR_MATERIAL);
        gluCylinder(dnaQuad, 0.04, 0.04, radius * 2.0, 8, 1);
        glDisable(GL_COLOR_MATERIAL);
        glPopMatrix();


        // Draw Backbone Atoms (Left and Right) 

        // Left Atom (Phosphate)
        glPushMatrix();
        glTranslatef(-radius, 0.0, 0.0);

        // White Backbone Color
        GLfloat bone_diff[] = { 0.9f, 0.9f, 0.9f, 1.0f };
        glMaterialfv(GL_FRONT, GL_DIFFUSE, bone_diff);

        glutSolidSphere(0.12, 12, 12);
        glPopMatrix();

        // Right Atom (Phosphate)
        glPushMatrix();
        glTranslatef(radius, 0.0, 0.0);
        glutSolidSphere(0.12, 12, 12);
        glPopMatrix();

        
        glPopMatrix();
    }

    // cleanup
    gluDeleteQuadric(dnaQuad);
    // Reset to generic material
    GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_DIFFUSE, default_mat);

    glEnable(GL_COLOR_MATERIAL);

    glPopMatrix();
}

void drawAtomModel() {
    glPushMatrix();
    glDisable(GL_COLOR_MATERIAL);

    glEnable(GL_NORMALIZE);

    // --- 1. GLOBAL SCALE ---
    glScalef(1.0f, 1.0f, 1.0f);

    // --- 2. THE NUCLEUS ---
    glPushMatrix();
    glScalef(0.8, 0.8, 0.8);

    // --- MATERIALS SETUP ---
    GLfloat red_col[] = { 0.9f, 0.1f, 0.1f, 1.0f };   // Red Color
    GLfloat blue_col[] = { 0.1f, 0.1f, 0.9f, 1.0f };  // Blue Color
    GLfloat white_spec[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // White Shine

    float atom_size = 0.4f;
    float offset = 0.3f;

    // Set Global Shine for all atoms in Nucleus
    glMaterialfv(GL_FRONT, GL_SPECULAR, white_spec); // White shiny highlights
    glMaterialf(GL_FRONT, GL_SHININESS, 50.0f);

    // --- DRAW ATOMS ---

    // Center Sphere (Proton - Blue)
    // FIX: Use GL_AMBIENT_AND_DIFFUSE to ensure deep color even in shadow
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, blue_col);
    glutSolidSphere(atom_size, 32, 32);

    // 1. Red Neutron
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, red_col);
    glPushMatrix(); glTranslatef(offset, 0.0, 0.0); glutSolidSphere(atom_size, 32, 32); glPopMatrix();

    // 2. Blue Proton
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, blue_col);
    glPushMatrix(); glTranslatef(-offset, 0.0, 0.0); glutSolidSphere(atom_size, 32, 32); glPopMatrix();

    // 3. Red Neutron
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, red_col);
    glPushMatrix(); glTranslatef(0.0, offset, 0.0); glutSolidSphere(atom_size, 32, 32); glPopMatrix();

    // 4. Blue Proton
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, blue_col);
    glPushMatrix(); glTranslatef(0.0, -offset, 0.0); glutSolidSphere(atom_size, 32, 32); glPopMatrix();

    // 5. Red Neutron
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, red_col);
    glPushMatrix(); glTranslatef(0.0, 0.0, offset); glutSolidSphere(atom_size, 32, 32); glPopMatrix();

    // 6. Blue Proton
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, blue_col);
    glPushMatrix(); glTranslatef(0.0, 0.0, -offset); glutSolidSphere(atom_size, 32, 32); glPopMatrix();

    glPopMatrix(); // End Nucleus


    // --- 3. THE ELECTRON SHELLS ---
    GLfloat silver_diff[] = { 0.6f, 0.6f, 0.65f, 1.0f };
    GLfloat silver_spec[] = { 0.9f, 0.9f, 0.9f, 1.0f };

    // Electron Material
    GLfloat elec_diff[] = { 1.0f, 0.9f, 0.0f, 1.0f };
    GLfloat elec_emit[] = { 0.4f, 0.4f, 0.0f, 1.0f };
    GLfloat no_emit[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    extern float vase_rotation_angle;

    for (int i = 0; i < 4; i++) {
        glPushMatrix();

        glRotatef(i * 45.0f, 0.0, 1.0, 0.0);
        glRotatef(45.0f, 1.0, 0.0, 0.0);

        // A. The Ring Path
        glMaterialfv(GL_FRONT, GL_DIFFUSE, silver_diff);
        glMaterialfv(GL_FRONT, GL_SPECULAR, silver_spec);
        glMaterialf(GL_FRONT, GL_SHININESS, 80.0f);
        glMaterialfv(GL_FRONT, GL_EMISSION, no_emit);

        glutSolidTorus(0.015, 1.5, 16, 64);

        // B. The Electron
        glPushMatrix();
        float speed = vase_rotation_angle * (2.5f + i * 0.8f);
        glRotatef(speed, 0.0, 0.0, 1.0);

        glTranslatef(1.5, 0.0, 0.0);

        glMaterialfv(GL_FRONT, GL_DIFFUSE, elec_diff);
        glMaterialfv(GL_FRONT, GL_EMISSION, elec_emit);
        glutSolidSphere(0.12, 16, 16);

        glPopMatrix();
        glPopMatrix();
    }

    GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, default_mat); // Reset both
    glMaterialfv(GL_FRONT, GL_EMISSION, no_emit);

    glDisable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glPopMatrix();
}

void drawNewtonsCradle() {
    glPushMatrix();

    glDisable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);

    // --- MATERIALS ---
    GLfloat chrome_amb[] = { 0.24725f, 0.1995f, 0.0745f, 1.0f };
    GLfloat chrome_diff[] = { 0.75164f, 0.60648f, 0.22648f, 1.0f };
    GLfloat chrome_spec[] = { 0.62828f, 0.5558f, 0.366065f, 1.0f };
    GLfloat chrome_shine[] = { 51.2f };

    GLfloat silver_amb[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat silver_diff[] = { 0.9f, 0.9f, 0.92f, 1.0f };
    GLfloat silver_spec[] = { 1.0f, 1.0f, 1.0f, 1.0f };  
    GLfloat silver_shine[] = { 80.0f };                  

    GLfloat wood_amb[] = { 0.4f, 0.2f, 0.1f, 1.0f };
    GLfloat wood_diff[] = { 0.6f, 0.3f, 0.15f, 1.0f };

    GLfloat string_col[] = { 0.9f, 0.9f, 0.9f, 1.0f };

    GLUquadric* cradleQuad = gluNewQuadric();
    gluQuadricNormals(cradleQuad, GLU_SMOOTH);

    // --- 1. THE BASE (Lowered slightly) ---
    glPushMatrix();
    // Move base down slightly so top surface is at Y=0
    glTranslatef(0.0, -0.1, 0.0);
    glMaterialfv(GL_FRONT, GL_AMBIENT, wood_amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, wood_diff);
    glMaterialf(GL_FRONT, GL_SHININESS, 10.0f);
    glScalef(3.0, 0.2, 1.5);
    glutSolidCube(1.0);
    glPopMatrix();


    float rail_height = 2.3f; // Raised to clear the floor

    glMaterialfv(GL_FRONT, GL_AMBIENT, silver_amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, silver_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, silver_spec);
    glMaterialfv(GL_FRONT, GL_SHININESS, silver_shine);

    float posts[4][2] = { {-1.3, -0.6}, {1.3, -0.6}, {-1.3, 0.6}, {1.3, 0.6} };

    // Vertical Posts
    for (int i = 0; i < 4; i++) {
        glPushMatrix();
        // Posts start at Y=-0.1 (base level)
        glTranslatef(posts[i][0], -0.1, posts[i][1]);
        glRotatef(-90, 1.0, 0.0, 0.0);
        // Height adjusted to match new rail_height
        gluCylinder(cradleQuad, 0.05, 0.05, rail_height + 0.1, 16, 2);
        glPopMatrix();
    }

    // Horizontal Rails
    glPushMatrix(); glTranslatef(-1.4, rail_height, 0.6); glRotatef(90, 0.0, 1.0, 0.0);
    gluCylinder(cradleQuad, 0.05, 0.05, 2.8, 16, 2); glPopMatrix();

    glPushMatrix(); glTranslatef(-1.4, rail_height, -0.6); glRotatef(90, 0.0, 1.0, 0.0);
    gluCylinder(cradleQuad, 0.05, 0.05, 2.8, 16, 2); glPopMatrix();


    // --- 3. THE BALLS & PHYSICS ---
    extern float vase_rotation_angle;

    float cycle = fmod(vase_rotation_angle * 2.0f, 360.0f);
    float max_swing = 50.0f;
    float rad_conversion = 3.14159f / 180.0f;

    float ball_radius = 0.25f;
    float string_len = 2.0f; // Explicit string length
    float spacing = ball_radius * 2.0f;
    float start_x = -spacing * 2.0f;

    for (int i = 0; i < 5; i++) {
        glPushMatrix();

        float current_angle = 0.0f;

       

        // Ball 0 (Leftmost): Active 0-180 degrees
        if (i == 0 || i == 1) {
            if (cycle < 180.0f) {
               
                float raw_sin = sin(cycle * rad_conversion);
                current_angle = -max_swing * fabs(raw_sin); 
            }
        }
        // Ball 4 (Rightmost): Active 180-360 degrees
        else if (i == 4 || i == 3) {
            if (cycle >= 180.0f) {
                float local_cycle = cycle - 180.0f;
                float raw_sin = sin(local_cycle * rad_conversion);
                
                current_angle = max_swing * fabs(raw_sin); 
            }
        }

        // Move to Pivot Point on the rail
        float pivot_x = start_x + (i * spacing);
        glTranslatef(pivot_x, rail_height, 0.0);

        // Apply Rotation
        glRotatef(current_angle, 0.0, 0.0, 1.0);

        // Draw Strings (V-Shape)
        glDisable(GL_LIGHTING);
        glLineWidth(1.5f);
        glColor3fv(string_col);
        glBegin(GL_LINES);
        // To Back Rail
        glVertex3f(0.0, 0.0, -0.6);
        glVertex3f(0.0, -string_len, 0.0); // Connect to ball center
        // To Front Rail
        glVertex3f(0.0, 0.0, 0.6);
        glVertex3f(0.0, -string_len, 0.0);
        glEnd();
        glEnable(GL_LIGHTING);
        glLineWidth(1.0f);

        // Draw Ball
        glTranslatef(0.0, -string_len, 0.0); // Move down to end of string

        glMaterialfv(GL_FRONT, GL_AMBIENT, chrome_amb);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, chrome_diff);
        glMaterialfv(GL_FRONT, GL_SPECULAR, chrome_spec);
        glMaterialfv(GL_FRONT, GL_SHININESS, chrome_shine);
        glutSolidSphere(ball_radius, 32, 32);

        glPopMatrix();
    }

    gluDeleteQuadric(cradleQuad);
    glDisable(GL_NORMALIZE);

    // Reset Material
    GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, default_mat);

    glEnable(GL_COLOR_MATERIAL);
    glPopMatrix();
}


// Draws a jagged line from (0,0,0) to a random point
void drawLightningBolt(float length) {
    glDisable(GL_LIGHTING); 
    glLineWidth(2.0f);

    // Electric Colors (Blue/Purple/White mix)
    glBegin(GL_LINE_STRIP);

    float x = 0.0f, y = 0.0f, z = 0.0f;
    int segments = 10;

    for (int i = 0; i <= segments; i++) {
        // Gradient: White at start -> Blue at tip
        float t = (float)i / segments;
        glColor3f(0.8f - t * 0.5f, 0.8f - t * 0.3f, 1.0f);

        glVertex3f(x, y, z);

        // Move Upwards
        y += length / segments;

        // Add Random Jitter (Chaos)
       // (rand() % 100) / 50.0f gives 0.0 to 2.0. Minus 1.0 gives -1.0 to 1.0.
        float jitter = 0.3f;
        x += ((rand() % 100) / 50.0f - 1.0f) * jitter;
        z += ((rand() % 100) / 50.0f - 1.0f) * jitter;
    }
    glEnd();

    glLineWidth(1.0f);
    glEnable(GL_LIGHTING);
}

void drawTeslaCoil(GLuint textureCoil){
    glPushMatrix();
    glDisable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);

    GLUquadric* teslaQuad = gluNewQuadric();
    gluQuadricNormals(teslaQuad, GLU_SMOOTH);

    // THE BASE (Wooden Cabinet) 
    
    GLfloat wood_amb[] = { 0.3f, 0.15f, 0.05f, 1.0f };
    GLfloat wood_diff[] = { 0.5f, 0.25f, 0.1f, 1.0f };
    GLfloat wood_spec[] = { 0.2f, 0.2f, 0.2f, 1.0f }; // Slight Varnish shine

    glMaterialfv(GL_FRONT, GL_AMBIENT, wood_amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, wood_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, wood_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 20.0f);

    glPushMatrix();
    glScalef(2.0, 0.8, 2.0); // Wide base
    glutSolidCube(1.0);
    glPopMatrix();


    // HE PRIMARY COIL (Thick base coil)
  
    GLfloat plastic_col[] = { 0.1f, 0.1f, 0.1f, 1.0f };
    GLfloat plastic_col_spec[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, plastic_col);
    glMaterialfv(GL_FRONT, GL_SPECULAR, plastic_col_spec);

    glPushMatrix();
    glTranslatef(0.0, 0.4, 0.0); // Sit on base
    glRotatef(-90, 1.0, 0.0, 0.0);
    
    gluCylinder(teslaQuad, 0.8, 0.8, 0.5, 32, 2);

    
    glTranslatef(0.0, 0.0, 0.5);
    gluDisk(teslaQuad, 0.0f, 0.8, 32, 32);
  

    glPopMatrix();

   


    // THE SECONDARY COIL (The Tall Copper Tower)
    

    glColor3f(1.0f, 1.0f, 1.0f);
    glBindTexture(GL_TEXTURE_2D, textureCoil);
    glEnable(GL_TEXTURE_2D);
    gluQuadricTexture(teslaQuad, GL_TRUE);

    glPushMatrix();
    glTranslatef(0.0, 0.4, 0.0);
    glRotatef(-90, 1.0, 0.0, 0.0);
    gluCylinder(teslaQuad, 0.4, 0.4, 3.5, 32, 10);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);

   
    // Material: Spun Aluminum (Bright Silver)
    GLfloat alum_diff[] = { 0.7f, 0.7f, 0.75f, 1.0f };
    GLfloat alum_spec[] = { 0.9f, 0.9f, 0.9f, 1.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, alum_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, alum_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 80.0f);

    glPushMatrix();
    glTranslatef(0.0, 3.9, 0.0); // On top of secondary coil
    glRotatef(90, 1.0, 0.0, 0.0); // Flat donut
    // Inner Radius 0.25 (thickness), Outer Radius 1.0 (size)
    glutSolidTorus(0.25, 1.0, 32, 32);
    glPopMatrix();


    // THE ELECTRICITY EFFECT
    

    glPushMatrix();
    glTranslatef(0.0, 4.0, 0.0); 

    // Animation: Using your global variable to make it chaotic
    // We simply use the changing angle to seed randomness implies movement
    // But rand() is called every frame in display loop, so it will flicker automatically!

    // Draw 5 random bolts
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        // Rotate randomly around Y to shoot in different directions
        float rot = (rand() % 360);
        float tilt = (rand() % 90);

        glRotatef(rot, 0.0, 1.0, 0.0);
        glRotatef(tilt, 1.0, 0.0, 0.0); // Angle upwards/outwards

        drawLightningBolt(2.5f); // Length 2.5
        glPopMatrix();
    }
    glPopMatrix();

    gluDeleteQuadric(teslaQuad);
    
    GLfloat default_mat[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, default_mat);

    glDisable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glPopMatrix();
}



//Draw the Glitchy Hologram Planet
// Now accepts the shared hologram state variables so everything matches
void drawHoloPlanet(GLuint textureID, float radius, float orbitRadius, float orbitSpeed, 
                   float alphaState, bool isGlitching, float jitterX) {
    
    extern float vase_rotation_angle;

    glPushMatrix();

    // 1. Orbit & Rotation
    glRotatef(vase_rotation_angle * (orbitSpeed * 0.5), 0.0, 1.0, 0.0);
    glTranslatef(orbitRadius, 0.0, 0.0);
    glRotatef(vase_rotation_angle * 5.0f, 0.0, 1.0, 0.0);
    glRotatef(-90, 1.0, 0.0, 0.0); 

    // 2. Apply Glitch Jitter (Shake)
    if (isGlitching) {
        glTranslatef(jitterX, 0.0, 0.0);
    }

    // 3. Texture & Blend Setup
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // 4. Draw Main Planet
    // Color tint: Blueish-White
    glColor4f(0.8f, 0.9f, 1.0f, alphaState); 
    
    // Emission: Glows with the fade cycle
    GLfloat glow[] = { 0.2f * alphaState, 0.2f * alphaState, 0.4f * alphaState, 1.0f };
    GLfloat holo_spec[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT, GL_EMISSION, glow);
    glMaterialfv(GL_FRONT, GL_SPECULAR, holo_spec);

    GLUquadric* planet = gluNewQuadric();
    gluQuadricTexture(planet, GL_TRUE);
    gluSphere(planet, radius, 32, 32);

    // 5. Draw Glitch Artifacts (Wireframe Shell)
    if (isGlitching) {
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_LIGHTING); // Pure bright lines
        glColor4f(0.5f, 0.8f, 1.0f, 0.4f); // Cyan wireframe
        
        // Draw a slightly offset, larger wireframe
        glPushMatrix();
        glScalef(1.1, 1.1, 1.1);
        glRotatef(rand() % 10, 0.0, 1.0, 0.0); // Random twist
        glutWireSphere(radius, 16, 16);
        glPopMatrix();

        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
    }

    gluDeleteQuadric(planet);
    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
    glMaterialfv(GL_FRONT, GL_EMISSION, holo_spec);
    glPopMatrix();
}

// holo projector

void drawHoloProjector(float alphaState, bool isGlitching, float jitter) {
    GLUquadric* projQuad = gluNewQuadric();
    gluQuadricNormals(projQuad, GLU_SMOOTH);

    //HARDWARE BASE (Sits on Y=0)
    glPushMatrix();
    glDisable(GL_COLOR_MATERIAL);
    glScalef(0.8, 0.8, 0.8);
    // Material: Dark Grey Metal
    glDisable(GL_BLEND);
    GLfloat metal_diff[] = { 0.2f, 0.2f, 0.25f, 1.0f };
    GLfloat metal_spec[] = { 0.5f, 0.5f, 0.6f, 1.0f };
    GLfloat proj_emission[] = { 0, 0, 0, 1 };
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, metal_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, metal_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 30.0f);
    glMaterialfv(GL_FRONT, GL_EMISSION, proj_emission);

    // Draw Cylinder Upwards (Rotated -90 around X)
    glPushMatrix();
    glRotatef(-90, 1.0, 0.0, 0.0); 
    
    // Main Body: Radius 1.2, Height 0.5 (Fits nicely on pedestal)
  
    gluCylinder(projQuad, 1.2, 1.0, 0.5, 8, 1); // Octagon shape

    // Top Cap (The metal rim)
    glTranslatef(0.0, 0.0, 0.5); 
    gluDisk(projQuad, 0.8, 1.0, 8, 1); // Ring
    glPopMatrix();


    // THE LENS (Glowing Center)
    // Sits slightly inside the top cap
    glPushMatrix();
    glTranslatef(0.0, 0.45, 0.0); // Slightly lower than 0.5
    glRotatef(-90, 1.0, 0.0, 0.0);
    
    glEnable(GL_BLEND);
    // Lens glows blue
    GLfloat lensGlow[] = { 0.0f, 0.5f * alphaState, 1.0f * alphaState, 1.0f };
    GLfloat proj_diff[] = { 0, 0, 1, 0.5 };
    glMaterialfv(GL_FRONT, GL_EMISSION, lensGlow);
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, proj_diff);
    
    gluDisk(projQuad, 0.0, 0.8, 32, 1);// Glass lens

    glPopMatrix();


    //THE LIGHT BEAM (Volumetric Cone) ---
    
    glPushMatrix();
    glTranslatef(0.0, 0.5, 0.0); 
    glRotatef(-90, 1.0, 0.0, 0.0); // Point UP

    if (isGlitching) glRotatef(jitter * 5.0f, 1.0, 0.0, 0.0); // Shake beam

    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE); // Soft transparency
    
    // Beam Color (Cyan, fades with alpha)
    float beamAlpha = 0.2f * alphaState; 
    glColor4f(0.0f, 0.0f, 1.0f, beamAlpha);
    
    GLfloat beamEmit[] = { 0.2f * alphaState, 0.4f * alphaState, 0.8f * alphaState, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, beamEmit);

    // Cone: Base 0.8 (Lens size) -> Top 4.0 (Spread) -> Height 7.0

    glEnable(GL_COLOR_MATERIAL);

    gluCylinder(projQuad, 0.8, 4.0, 7.0, 32, 2);
    
    // Glitch Artifact (Double beam)
    if (isGlitching) {
         glColor4f(1.0f, 0.2f, 0.2f, beamAlpha); 
         glRotatef(2.0, 1.0, 0.0, 0.0);
         gluCylinder(projQuad, 0.7, 4.2, 7.0, 16, 2);
    }

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopMatrix();

    glPopMatrix(); // End Hardware Group
    gluDeleteQuadric(projQuad);
}

// MAIN FUNCTION: Draw Solar System 
void drawHoloSolarSystem() {
    extern float vase_rotation_angle;
    extern GLuint texSun, texMercury, texVenus, texEarth, texMars, texJupiter, texSaturn, texUranus, texNeptune;

    //  CALCULATE STATE 
    float time = vase_rotation_angle * 0.008f;
    float lifeCycle = (sin(time) + 1.0f) / 2.0f;
    float noise = (float)(rand() % 100) / 100.0f;
    bool isGlitching =  (noise > 0.94f);
    float jitter = (noise - 0.94f) * 1.0f;
    float flicker = isGlitching ? 0.3f : 1.0f;
    float masterAlpha = 0.85f * lifeCycle * flicker;

    glPushMatrix();

    // DRAW PROJECTOR (AT LOCAL ORIGIN 0,0,0)
    drawHoloProjector(masterAlpha, isGlitching, jitter);

    // Exit early if invisible to save performance
    if (lifeCycle < 0.05f) { glPopMatrix(); return; }


    // DRAW SOLAR SYSTEM (FLOATING ABOVE) 

    // HEIGHT ADJUSTMENT: Move up 3.0 units from the projector base
    glTranslatef(0.0, 8.0, 0.0);

    // Tilt for viewing angle
    glRotatef(12, 1.0, 0.0, 0.0);

    // SUN (Center of the floating system)
    glPushMatrix();
    if (isGlitching) glTranslatef(jitter, 0.0, jitter);
    glRotatef(vase_rotation_angle * 0.5f, 0.0, 1.0, 0.0);
    glRotatef(-90, 1.0, 0.0, 0.0);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texSun);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    glColor4f(1.0f, 0.9f, 0.7f, masterAlpha);
    GLfloat sunGlow[] = { 1.0f * lifeCycle, 0.8f * lifeCycle, 0.4f * lifeCycle, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, sunGlow);

    GLUquadric* sunQuad = gluNewQuadric();
    gluQuadricTexture(sunQuad, GL_TRUE);
    gluSphere(sunQuad, 1.2, 32, 32); // Radius 1.2

    if (isGlitching) {
        glDisable(GL_TEXTURE_2D);
        glDisable(GL_LIGHTING);
        glColor4f(1.0f, 1.0f, 0.0f, 0.5f);
        glutWireSphere(1.3, 16, 16);
        glEnable(GL_LIGHTING);
        glEnable(GL_TEXTURE_2D);
    }
    gluDeleteQuadric(sunQuad);
    glPopMatrix();

    // PLANETS (Adjusted Orbit Distances to be tighter)
    drawHoloPlanet(texMercury, 0.25f, 2.0f, 2.0f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texVenus, 0.4f, 3.5f, 1.2f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texEarth, 0.45f, 5.0f, 1.0f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texMars, 0.35f, 6.5f, 0.8f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texJupiter, 1.0f, 9.5f, 0.4f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texSaturn, 0.9f, 12.5f, 0.3f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texUranus, 0.7f, 15.5f, 0.2f, masterAlpha, isGlitching, jitter);
    drawHoloPlanet(texNeptune, 0.7f, 18.5f, 0.1f, masterAlpha, isGlitching, jitter);

    // ORBIT RINGS
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glLineWidth(1.0f);
    float dists[] = { 2.0, 3.5, 5.0, 6.5, 9.5, 12.5, 15.5, 18.5 };

    for (int i = 0; i < 8; i++) {
        glPushMatrix();
        glRotatef(90, 1.0, 0.0, 0.0);
        if (isGlitching) {
            glColor4f(1.0f, 0.2f, 0.2f, masterAlpha * 0.7f);
            glTranslatef(jitter * 2, 0, 0);
        }
        else {
            glColor4f(0.2f, 0.4f, 1.0f, masterAlpha * 0.3f);
        }
        glutWireTorus(0.01, dists[i], 32, 64);
        glPopMatrix();
    }
    glEnable(GL_LIGHTING);
    glDisable(GL_BLEND);

    glPopMatrix();
}

void drawSkyDome(float radius) {
    extern GLuint texSky;

    glPushMatrix();

    
    glDisable(GL_LIGHTING);

   
    // 2. SETUP TEXTURE
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texSky);

    // Use GL_REPLACE so the texture color is used exactly as is (no lighting tint)
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);

   
    GLUquadric* skyQuad = gluNewQuadric();
    gluQuadricNormals(skyQuad, GLU_SMOOTH);
    gluQuadricTexture(skyQuad, GL_TRUE);

    // CRITICAL: This flips the normals so we see the texture from the INSIDE
    gluQuadricOrientation(skyQuad, GLU_INSIDE);

    // Rotate 90 degrees so the "poles" of the texture are at top/bottom
    glRotatef(-90, 1.0, 0.0, 0.0);

    gluSphere(skyQuad, radius, 32, 32);

    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

    // 4. CLEANUP
    gluDeleteQuadric(skyQuad);
    glDisable(GL_TEXTURE_2D);

    // Restore Lighting for the rest of the scene
    glEnable(GL_LIGHTING);
    // glDepthMask(GL_TRUE); // If you disabled it above

    glPopMatrix();
}