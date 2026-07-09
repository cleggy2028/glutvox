#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#include <GL/glut.h>
#include <GL/glu.h>

#include "hmap.h"

#define IGNORE(x) (void)(x)

uint16_t const winWidth = 640, winHeight = 480; float horizonHeight = 240;
float px = 512, py = 512, pz = 25*winHeight, theta = 0; float sinT =  0; float cosT = 1; float vertVel = 0; //player position
extern const uint8_t hmap[1024][1024]; //heightmap

extern const uint8_t cmap_r[1024][1024]; //colourmap
extern const uint8_t cmap_g[1024][1024];
extern const uint8_t cmap_b[1024][1024];

struct keyStates {
    uint8_t w_state   :     1;
    uint8_t a_state   :     1;
    uint8_t s_state   :     1;
    uint8_t d_state   :     1;
    uint8_t h_state   :     1;
    uint8_t j_state   :     1;
    uint8_t k_state   :     1;
    uint8_t l_state   :     1;
    uint8_t e_state   :     1;
    uint8_t q_state   :     1;
    uint8_t z_state   :     1;
};     struct keyStates keyStates = {.w_state = 0, .a_state = 0, .s_state = 0, .d_state = 0, .h_state = 0, .j_state = 0, .k_state = 0, .l_state = 0, .e_state = 0, .q_state = 0, .z_state = 0};


void keyDown(uint8_t key, int x, int y) {
    IGNORE(x);IGNORE(y);
    switch (key) {
        case 'w':
            keyStates.w_state = 1;
            break;
        case 's':
            keyStates.s_state = 1;
            break;
        case 'a':
            keyStates.a_state = 1;
            break;
        case 'd':
            keyStates.d_state = 1;
            break;
        case 'h':
            keyStates.h_state = 1;
            break;
        case 'k':
            keyStates.k_state = 1;
            break;
        case 'j':
            keyStates.j_state = 1;
            break;
        case 'l':
            keyStates.l_state = 1;
            break;
        case 'q':
            keyStates.q_state = 1;
            break;
        case 'e':
            keyStates.e_state = 1;
            break;
        case 'z':
            keyStates.z_state ++;
            break;
    }
}

void keyUp(uint8_t key, int x, int y) {
    IGNORE(x);IGNORE(y);
    switch (key) {
        case 'w':
            keyStates.w_state = 0;
            break;
        case 's':
            keyStates.s_state = 0;
            break;
        case 'a':
            keyStates.a_state = 0;
            break;
        case 'd':
            keyStates.d_state = 0;
            break;
        case 'h':
            keyStates.h_state = 0;
            break;        
        case 'k':
            keyStates.k_state = 0;
            break;
        case 'j':
            keyStates.j_state = 0;
            break;
        case 'l':
            keyStates.l_state = 0;
            break;
        case 'q':
            keyStates.q_state = 0;
            break;
        case 'e':
            keyStates.e_state = 0;
            break;
        case ' ':
            pz++; vertVel = 500;
            break;
    }
}

void physics(int value) {
    IGNORE(value);
    if (keyStates.w_state == 1) {py -= cosT; px-=sinT;}
    if (keyStates.s_state == 1) {py += cosT; px+=sinT;}
    if (keyStates.a_state == 1) {px -= cosT; py+=sinT;}
    if (keyStates.d_state == 1) {px += cosT; py-=sinT;}
    if (keyStates.h_state == 1) {theta += 0.03; sinT =  sin(theta); cosT = cos(theta);}
    if (keyStates.j_state == 1) {horizonHeight += 10;}
    if (keyStates.k_state == 1) {horizonHeight -= 10;}
    if (keyStates.l_state == 1) {theta -= 0.03; sinT =  sin(theta); cosT = cos(theta);}
    if (keyStates.e_state == 1) {pz += winHeight;}
    if (keyStates.q_state == 1) {pz -= winHeight;}
    if (keyStates.z_state == 1) {
        if ((int) pz > 0.5*winHeight*hmap[(int)px][(int)py] + 5*winHeight) {
            vertVel -= 9.81;
            pz += vertVel;
        }
        else {
            vertVel = 0; pz = 0.5*winHeight*hmap[(int)px][(int)py] + 5*winHeight;
        }
    }
        else {vertVel = 0;} //reset falling velocity after noclip is enabled
    glutPostRedisplay();
    glutTimerFunc(16, physics, 0);

}


void render(uint16_t terrHeight, float horizonHeight, uint16_t winWidth, uint16_t renderDistance ) { //horizonHeight = y-pixel where horizon line is drawn
    uint16_t z = 1,i = 0, k = 0; float dz = 1; //lineLeft and lineRight are the left and right x-coordinates of the line to be drawn at depth z
    
    uint16_t* yBuff = malloc(winWidth*sizeof(uint16_t));
    for (k = 0; k < winWidth; k++) {
        yBuff[k] = 0;
    } //initialise y buffer
    while (z < renderDistance) {
        
        //find line on map
        float lineLeftx = (float) -cosT*z -sinT*z + px, lineRightx = (float) cosT*z - sinT*z + px;  
        float lineLefty = (float) sinT*z - cosT*z + py; float lineRighty = (float) -sinT*z - cosT*z + py;

        float dx = (lineRightx - lineLeftx) / (float) winWidth; float dy = (lineRighty - lineLefty) / (float) winWidth;
        //draw vertical line for each pixel in the screen width
        for (i = 0; i < winWidth; i++) {
            int x = (int) lineLeftx; int y = (int) lineLefty;
            if (x < 0 || y < 0 || x>= 1024 || y >= 1024) {
                lineLeftx += dx; lineLefty += dy;
                continue; //skip if out of bounds
            }

            float h = (float)0.5*winHeight*hmap[x][y];
            float screenLineHeight = ((float)(-terrHeight  + h)) / (float)z + horizonHeight;

            if (screenLineHeight < 0.0f) {
                lineLeftx += dx; lineLefty += dy;
                continue; //skip if line is above the screen
            }
            if (screenLineHeight > yBuff[i]) {
                glColor3ub((GLubyte)(cmap_r[x][y]), (GLubyte)(cmap_g[x][y]), (GLubyte)(cmap_b[x][y]));
                glLineWidth(1.0f);glBegin(GL_LINES);glVertex2i(i, yBuff[i]);glVertex2i(i, (int)screenLineHeight);glEnd();
                yBuff[i] = screenLineHeight;
            }
            lineLeftx += dx; lineLefty += dy;
        }
        z+=(int)dz; dz+=0.01;
    }
    free(yBuff);
    yBuff = NULL;
}

static void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    render(pz, horizonHeight, winWidth, 2048);
    glutSwapBuffers();
}

void init() {
    glClearColor(0.4, 0.6, 0.8, 1.0);
    gluOrtho2D(0.0, (float)winWidth, 0.0, (float)winHeight);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winWidth, winHeight);
    glutCreateWindow("GLUT project");
    init();
    glutIgnoreKeyRepeat(1);
    glutDisplayFunc(display);
    glutTimerFunc(0, physics, 0);
    glutKeyboardFunc(keyDown);
    glutKeyboardUpFunc(keyUp);
    glutMainLoop();
    return 0;
}