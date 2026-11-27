#include <windows.h>
#include<cstdio>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#define PI 3.14159265358979323846

void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-500, 500, -300, 300);
}

void drawFilledCircle(float cx, float cy, float r, int segments = 120) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments; i++) {
        float ang = 2.0f * PI * i / segments;
        glVertex2f(cx + r * cosf(ang), cy + r * sinf(ang));
    }
    glEnd();
}
float cloudMove = 0;
float birdMove1 = -500;
float birdMove2 = -200;
float birdMove3 =  100;
float bigBoatMove1 = 0;
float bigBoatMove2 = 0;
float wheelAngle = 0.0f;
float hUpX = -417;
float hUpY = -271;
float hUpTargetY = -200;
int humanDir = 0;
bool wheelRun = true;

void update(int value)
{
    // clouds
    cloudMove += 0.2f;
    if (cloudMove > 1200) cloudMove = -1200;

    // birds
    birdMove1 += 2.0f;
    birdMove2 += 1.4f;
    birdMove3 += 1.8f;
    if (birdMove1 > 650) birdMove1 = -650;
    if (birdMove2 > 650) birdMove2 = -650;
    if (birdMove3 > 650) birdMove3 = -650;

    // BIG BOAT 1
    bigBoatMove1 += 0.3f;
    if (bigBoatMove1 > 700) bigBoatMove1 = 700;

    // BIG BOAT 2
    bigBoatMove2 -= 0.2f;
    if (bigBoatMove2 < -700) bigBoatMove2 = 700;

    // human move
    float step = 1.5f;
    if (humanDir == 1) hUpY += step;
    if (humanDir == 2) hUpY -= step;
    if (humanDir == 3) hUpX -= step;
    if (humanDir == 4) hUpX += step;

    // nagordola
    if (wheelRun)
    {
        wheelAngle += 0.4f;
        if (wheelAngle >= 360) wheelAngle -= 360;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}



void handleKeypress(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 'w': humanDir = 1; break;
        case 's': humanDir = 2; break;
        case 'a': humanDir = 3; break;
        case 'd': humanDir = 4; break;
        case ' ': humanDir = 0; break;
        case 'p':
        case 'P':
            wheelRun = !wheelRun;
            break;

    }
    glutPostRedisplay();
}
void SpecialInput(int key, int x, int y)
{
    switch(key)
    {
        case GLUT_KEY_UP:    humanDir = 1; break;
        case GLUT_KEY_DOWN:  humanDir = 2; break;
        case GLUT_KEY_LEFT:  humanDir = 3; break;
        case GLUT_KEY_RIGHT: humanDir = 4; break;
    }
    glutPostRedisplay();
}
void playSound()
{
    PlaySound(TEXT("village_festival.wav"), NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
}
void drawCloud(float x, float y, float s) {

    glColor3f(1.0f, 1.0f, 1.0f);
    drawFilledCircle(x,y,18 * s);
    drawFilledCircle(x + 20 * s,  y + 8 * s, 22 * s);
    drawFilledCircle(x + 45 * s,  y, 18 * s);
    drawFilledCircle(x + 25 * s,  y - 10*s,  20 * s);
}
void drawHill(float x, float y, float w, float h) {

    glBegin(GL_TRIANGLES);
        glVertex2f(x,        y);
        glVertex2f(x + w/2,  y + h);
        glVertex2f(x + w,    y);
    glEnd();
}


void drawBird(float x, float y, float s) {

    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(x,y);
        glVertex2f(x + 10*s, y + 6*s);

        glVertex2f(x + 10*s,y + 6*s);
        glVertex2f(x + 20*s,y);
    glEnd();
}

void drawRect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawTriangle(float x1,float y1,float x2,float y2,float x3,float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1,y1);
    glVertex2f(x2,y2);
    glVertex2f(x3,y3);
    glEnd();
}

void Tree(float x, float y, float s)
{
    glColor3f(0.50f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2f(x - 10*s, y);
        glVertex2f(x + 10*s, y);
        glVertex2f(x + 10*s, y + 130*s);
        glVertex2f(x - 10*s, y + 130*s);
    glEnd();


    glBegin(GL_QUADS);

        glVertex2f(x - 10*s, y + 90*s);
        glVertex2f(x +  2*s, y + 90*s);
        glVertex2f(x - 22*s, y + 115*s);
        glVertex2f(x - 30*s, y + 115*s);

        glVertex2f(x -  2*s, y + 95*s);
        glVertex2f(x + 10*s, y + 95*s);
        glVertex2f(x + 30*s, y + 120*s);
        glVertex2f(x + 22*s, y + 120*s);
    glEnd();


    glColor3f(0.55f, 0.65f, 0.20f);
    drawFilledCircle(x,y + 180*s, 60*s);
    drawFilledCircle(x - 45*s,y + 150*s, 45*s);
    drawFilledCircle(x + 45*s,y + 150*s, 45*s);
    drawFilledCircle(x - 20*s,y + 205*s, 38*s);
    drawFilledCircle(x + 25*s,y + 205*s, 38*s);

  glEnd();
}

void Nagordola(int cx, int cy, float angle)
{
    glColor3f(0.45f, 0.25f, 0.10f);
    glLineWidth(10);
    glBegin(GL_LINES);
        glVertex2i(cx - 70, cy - 120); glVertex2i(cx, cy );
        glVertex2i(cx + 70, cy - 120); glVertex2i(cx, cy );
        glVertex2i(cx - 100, cy - 120); glVertex2i(cx + 100, cy - 120);
    glEnd();

    glPushMatrix();
    glTranslatef((float)cx, (float)cy, 0.0f);
    glRotatef(angle, 0.0f, 0.0f, 1.0f);

    // outer circle
    glColor3f(0,0,0);
    glLineWidth(4);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i += 10)
    {
        float a = i * PI / 180;
        glVertex2f(75 * cos(a), 75 * sin(a));
    }
    glEnd();

    // spokes
    glBegin(GL_LINES);
    for (int i = 0; i < 360; i += 45)
    {
        float a = i * PI / 180;
        glVertex2f(0, 0);
        glVertex2f(75 * cos(a), 75 * sin(a));
    }
    glEnd();

    // center hub
    glColor3f(0.3f, 0.3f, 0.3f);
    drawFilledCircle(0, 0, 6);

    // seats
    int r = 75;
    for (int i = 0; i < 360; i += 45)
    {
        float a = i * PI / 180;
        float sx = r * cos(a);
        float sy = r * sin(a);

        glPushMatrix();
        glTranslatef(sx, sy, 0.0f);
        glRotatef(-angle, 0.0f, 0.0f, 1.0f);

        glColor3f(0,0,0);
        glBegin(GL_LINES);
            glVertex2i(0, 0);
            glVertex2i(0, -10);
        glEnd();

        glColor3f(0.9f, 0.2f, 0.2f);
        glBegin(GL_QUADS);
            glVertex2i(-8, -10);
            glVertex2i( 8, -10);
            glVertex2i( 8, -22);
            glVertex2i(-8, -22);
        glEnd();

        glPopMatrix();
    }

    glPopMatrix();
}

void House()
{  glColor3f(0.85f, 0.70f, 0.35f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-500.0,-20.0);
    glVertex2f(-398.0,-84.1);
    glVertex2f(-500.0,-94.5);
    glEnd();

 glColor3f(0.75f, 0.60f, 0.30f);

    glBegin(GL_QUADS);
    glVertex2f(-408.0,-84.98);
    glVertex2f(-400.0,-160.0);
    glVertex2f(-500.0,-180.5);
    glVertex2f(-500.0,-94.5);
    glEnd();

    glColor3f(0.25f, 0.15f, 0.08f);

    glBegin(GL_QUADS);
    glVertex2f(-450.25,-128.5);
    glVertex2f(-424.0,-122.3);
    glVertex2f(-422.,-165.8);
    glVertex2f(-450.0,-170.33);
    glEnd();


    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2f(-500.0,-127.0);
    glVertex2f(-477.0,-126.3);
    glVertex2f(-475.7,-149.33);
    glVertex2f(-500.0,-151.4);

    glEnd();
//stall
    glColor3f(1, 0, 0);
    glBegin(GL_QUADS);
        glVertex2i(-390, -38);
        glVertex2i(-308, -25);
        glVertex2i(-266, -45);
        glVertex2i(-344, -63);
    glEnd();

     glColor3f(1, 0, 0);
    glBegin(GL_QUADS);
        glVertex2i(-390, -38);
        glVertex2i(-308, -25);
        glVertex2i(-266, -45);
        glVertex2i(-344, -63);
    glEnd();

    glColor3f(0.50f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-319, -57);
        glVertex2i(-315, -56);
        glVertex2i(-313, -97);
        glVertex2i(-319, -96);
    glEnd();

      glColor3f(0.50f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-272, -47);
        glVertex2i(-268, -45);
        glVertex2i(-269, -132);
        glVertex2i(-273, -132);
    glEnd();

      glColor3f(0.50f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-386, -40);
        glVertex2i(-382, -42);
        glVertex2i(-382, -137);
        glVertex2i(-385, -137);
    glEnd();
    //box
      glColor3f(0.50f, 0.0f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-374, -109);
        glVertex2i(-346, -119);
        glVertex2i(-346, -148);
        glVertex2i(-372, -140);
    glEnd();

      glColor3f(0.50f, 0.0f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-345, -120);
        glVertex2i(-280, -105);
        glVertex2i(-278, -132);
        glVertex2i(-343, -149);
    glEnd();

       glColor3f(0.50f, 0.5f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-374, -109);
        glVertex2i(-319, -97);
        glVertex2i(-280, -105);
        glVertex2i(-344, -120);
    glEnd();


glColor3f(0.65f, 0.35f, 0.15f);
glBegin(GL_QUADS);
    glVertex2i(-354, -108);
    glVertex2i(-322, -101);
    glVertex2i(-302, -108);
    glVertex2i(-339, -116);
glEnd();

glPointSize(6);
glBegin(GL_POINTS);

    glColor3f(1,0,0);
    glVertex2i(-340, -110);
    glVertex2i(-330, -108);

    glColor3f(1.0f, 0.6f, 0.0f);
    glVertex2i(-320, -110);
    glVertex2i(-315, -107);

    glColor3f(0.0f, 0.7f, 0.0f);
    glVertex2i(-325, -113);

glEnd();



      glColor3f(0.50f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
        glVertex2i(-348, -60);
        glVertex2i(-344, -63);
        glVertex2i(-343, -152);
        glVertex2i(-347, -152);
    glEnd();


    //stal2

glColor3f(1, 0.5, 0.8);
glBegin(GL_QUADS);
    glVertex2i(-220, -38);
    glVertex2i(-138, -25);
    glVertex2i(-96,  -45);
    glVertex2i(-174, -63);
glEnd();

// poles
glColor3f(0.50f, 0.28f, 0.12f);
glBegin(GL_QUADS);
    glVertex2i(-149, -57);
    glVertex2i(-145, -56);
    glVertex2i(-143, -97);
    glVertex2i(-149, -96);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(-102, -47);
    glVertex2i(-98,  -45);
    glVertex2i(-99,  -132);
    glVertex2i(-103, -132);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(-216, -40);
    glVertex2i(-212, -42);
    glVertex2i(-212, -137);
    glVertex2i(-215, -137);
glEnd();

// boxes
glColor3f(0.50f, 0.0f, 0.12f);
glBegin(GL_QUADS);
    glVertex2i(-204, -109);
    glVertex2i(-176, -119);
    glVertex2i(-176, -148);
    glVertex2i(-202, -140);
glEnd();

glBegin(GL_QUADS);
    glVertex2i(-175, -120);
    glVertex2i(-110, -105);
    glVertex2i(-108, -132);
    glVertex2i(-173, -149);
glEnd();

// table
glColor3f(0.50f, 0.5f, 0.12f);
glBegin(GL_QUADS);
    glVertex2i(-204, -109);
    glVertex2i(-149, -97);
    glVertex2i(-110, -105);
    glVertex2i(-174, -120);
glEnd();

// basket
glColor3f(0.65f, 0.35f, 0.15f);
glBegin(GL_QUADS);
    glVertex2i(-184, -108);
    glVertex2i(-152, -101);
    glVertex2i(-132, -108);
    glVertex2i(-169, -116);
glEnd();

// fruits
glPointSize(6);
glBegin(GL_POINTS);
    glColor3f(1,0,0);
    glVertex2i(-170, -110);
    glVertex2i(-160, -108);

    glColor3f(1,0.6f,0);
    glVertex2i(-150, -110);
    glVertex2i(-145, -107);

    glColor3f(0,0.7f,0);
    glVertex2i(-155, -113);
glEnd();

// side pole
glColor3f(0.50f, 0.28f, 0.12f);
glBegin(GL_QUADS);
    glVertex2i(-178, -60);
    glVertex2i(-174, -63);
    glVertex2i(-173, -152);
    glVertex2i(-177, -152);
glEnd();

//house 2
glColor3f(0.72f, 0.55f, 0.35f);

    glBegin(GL_TRIANGLES);
    glVertex2f(351.0,-149.0);
    glVertex2f(373.0,-205.0);
    glVertex2f(317.0,-205.0);
    glEnd();

   glColor3f(0.85f, 0.70f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(340.0,-122.0);
    glVertex2f(351.0,-149.0);
    glVertex2f(317.0,-205.0);
    glVertex2f(288.0,-205.0);
    glEnd();

  glColor3f(0.85f, 0.70f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(340.0,-122.0);
    glVertex2f(500.0,-121.5);
    glVertex2f(500.0,-205.0);
    glVertex2f(373.0,-205.0);
    glEnd();

glColor3f(0.65f, 0.48f, 0.30f);

    glBegin(GL_QUADS);
    glVertex2f(373.0,-205.0);
    glVertex2f(500.0,-205.0);
    glVertex2f(500.0,-300.0);
    glVertex2f(372.5,-300.0);
    glEnd();

   glColor3f(0.72f, 0.55f, 0.35f);

    glBegin(GL_QUADS);
    glVertex2f(317.0,-205.0);
    glVertex2f(373.0,-205.0);
   glVertex2f(372.5,-300.0);
    glVertex2f(318.0,-272.0);
    glEnd();

  glColor3f(0.90f, 0.90f, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(333.5,-227.99);
    glVertex2f(355.7,-231.7);
    glVertex2f(355.73,-260.6);
    glVertex2f(333.31,-254.0);
    glEnd();

glColor3f(0.30f, 0.15f, 0.08f);
    glBegin(GL_QUADS);
    glVertex2f(449.0,-229.0);
    glVertex2f(500.0,-229.0);
    glVertex2f(500.0,-300.0);
    glVertex2f(450.0,-300.0);

    glEnd();


}
void Boat(int x, int y)
{
    glColor3f(0.55f, 0.30f, 0.12f);
    glBegin(GL_POLYGON);
        glVertex2i(x - 60, y);
        glVertex2i(x + 60, y);
        glVertex2i(x + 40, y - 20);
        glVertex2i(x - 40, y - 20);
    glEnd();

    glColor3f(0,0,0);
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
        glVertex2i(x - 60, y);
        glVertex2i(x + 60, y);
        glVertex2i(x + 40, y - 20);
        glVertex2i(x - 40, y - 20);
    glEnd();

    glColor3f(0.70f, 0.45f, 0.20f);
    glBegin(GL_QUADS);
        glVertex2i(x - 25, y - 5);
        glVertex2i(x + 25, y - 5);
        glVertex2i(x + 20, y - 15);
        glVertex2i(x - 20, y - 15);
    glEnd();
}

void BoatOnly(int x, int y)
{
    glColor3f(0.50f, 0.25f, 0.10f);
    glBegin(GL_POLYGON);
        glVertex2i(x - 55, y);
        glVertex2i(x + 55, y);
        glVertex2i(x + 40, y - 18);
        glVertex2i(x - 40, y - 18);
    glEnd();

    glColor3f(0,0,0);
    glBegin(GL_LINE_LOOP);
        glVertex2i(x - 55, y);
        glVertex2i(x + 55, y);
        glVertex2i(x + 40, y - 18);
        glVertex2i(x - 40, y - 18);
    glEnd();
}

void Human(int x, int y, float r, float g, float b)
{
    // head
    glColor3f(1.0f, 0.8f, 0.6f);
    drawFilledCircle(x, y + 24, 6);

    // body
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2i(x - 10, y + 18);
    glVertex2i(x + 10, y + 18);
    glVertex2i(x + 10, y - 10);
    glVertex2i(x - 10, y - 10);
    glEnd();

    // hands
    glColor3f(1.0f, 0.8f, 0.6f);
    glBegin(GL_QUADS);
    glVertex2i(x - 18, y + 12);
    glVertex2i(x - 10, y + 12);
    glVertex2i(x - 10, y);
    glVertex2i(x - 18, y);

    glVertex2i(x + 10, y + 12);
    glVertex2i(x + 18, y + 12);
    glVertex2i(x + 18, y);
    glVertex2i(x + 10, y);
    glEnd();

    // legs
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2i(x - 8, y - 10);
        glVertex2i(x - 2, y - 10);
        glVertex2i(x - 2, y - 30);
        glVertex2i(x - 8, y - 30);

        glVertex2i(x + 2, y - 10);
        glVertex2i(x + 8, y - 10);
        glVertex2i(x + 8, y - 30);
        glVertex2i(x + 2, y - 30);
    glEnd();
}


void big_boat(){
    glColor3f(0.50f, 0.25f, 0.10f);
    glBegin(GL_QUADS);
        glVertex2f(-27, 39.16);
        glVertex2f(100, 40);
        glVertex2f(62.8, 17.7);
        glVertex2f(15.4, 17.1);
    glEnd();

glColor3f(0.85f, 0.70f, 0.35f);
    glBegin(GL_TRIANGLES);
     glVertex2f(19.8,66.4);
    glVertex2f(32.3,39.5);
     glVertex2f(8.8,39.7);
    glEnd();

    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(19.8,66.4);
    glVertex2f(63.7, 66.4);
    glVertex2f(80, 39.5);
    glVertex2f(32.3,39.5);

    glEnd();


}
void big_boat_2(){
    glColor3f(0.50f, 0.25f, 0.10f);
    glBegin(GL_QUADS);
        glVertex2f(-87, 119.16);
        glVertex2f(40,  120);
        glVertex2f(2.8, 97.7);
        glVertex2f(-44.6, 97.1);
    glEnd();

    glColor3f(0.85f, 0.70f, 0.35f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-40.2, 146.4);
        glVertex2f(-27.7, 119.5);
        glVertex2f(-51.2, 119.7);
    glEnd();

    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(-40.2, 146.4);
        glVertex2f(3.7,   146.4);
        glVertex2f(20,    119.5);
        glVertex2f(-27.7, 119.5);
    glEnd();
}


void display() {
    glClearColor(1, 1, 1, 1);
    glClear(GL_COLOR_BUFFER_BIT);
//SKY
    glColor3f(0.5, 0.8, 1.0);
    glBegin(GL_QUADS);
        glVertex2i(-500, 150);
        glVertex2i(500, 150);
        glVertex2i(500, 300);
        glVertex2i(-500, 300);
    glEnd();

    // SUN
    glColor3f(1.0f, 0.85f, 0.10f);
    drawFilledCircle(380, 250, 35);

    glColor3f(1.0f, 0.65f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 120; i++) {
        float ang = 2.0f * PI * i / 120;
        glVertex2f(380 + 35 * cosf(ang), 250 + 35 * sinf(ang));
    }
    glEnd();


// CLOUDS
drawCloud(-350 + cloudMove, 240, 1.2f);
drawCloud(-120 + cloudMove, 265, 1.0f);
drawCloud( 120 + cloudMove, 235, 1.1f);
drawCloud( 250 + cloudMove, 270, 0.9f);



//GD
 glColor3f(0.75f, 0.60f, 0.45f);

    glBegin(GL_QUADS);
        glVertex2i(-500, -300);
        glVertex2i(500, -300);
        glVertex2i(500, -200);
        glVertex2i(-500, -200);
    glEnd();

   glColor3f(0.75f, 0.60f, 0.45f);
glBegin(GL_POLYGON);
   glVertex2i(-500,59);
    glVertex2i(-213, 44);
    glVertex2i(-36, -23);
    glVertex2i(100, -100);
    glVertex2i(200, -200);
    glVertex2i(-500,-200);
glEnd();

//river
   glColor3f(0.5f, 0.85f, 1.0f);
glBegin(GL_POLYGON);
    glVertex2f(-500, 150);
    glVertex2f( 500, 150);
    glVertex2i(500, -200);
    glVertex2i(200, -200);
    glVertex2i(100, -100);
    glVertex2i(-36, -23);
    glVertex2i(-213, 44);
    glVertex2i(-500,59);
glEnd();


glColor3f(0.10f, 0.65f, 0.15f);
// hills
drawHill(-520, 150, 180, 60);
drawHill(-380, 150, 220, 80);
drawHill(-200, 150, 200, 70);
drawHill( -40, 150, 220, 85);
drawHill( 160, 150, 190, 65);
drawHill( 310, 150, 230, 90);
drawHill( 500, 150, 200, 60);

glColor3f(0.10f, 0.10f, 0.10f);

// bird
drawBird(birdMove1, 265 + 6*sinf(birdMove1 * 0.02f), 1.0f);
drawBird(birdMove1 + 40, 250 + 6*sinf(birdMove1 * 0.02f), 0.8f);
drawBird(birdMove2, 275 + 5*sinf(birdMove2 * 0.025f), 1.1f);
drawBird(birdMove2 + 35, 260 + 5*sinf(birdMove2 * 0.025f), 0.9f);
drawBird(birdMove3, 255 + 4*sinf(birdMove3 * 0.03f), 0.9f);
drawBird(birdMove3 + 30, 245 + 4*sinf(birdMove3 * 0.03f), 0.75f);


Boat(90,-100 );
Boat(110, -110);
Boat(133, -124);
Nagordola(-15, -90, wheelAngle);

// BIG BOAT 1
glPushMatrix();
glTranslatef(bigBoatMove1, 0, 0);
big_boat();
glPopMatrix();

// BIG BOAT 2
glPushMatrix();
glTranslatef(bigBoatMove2, 0, 0);
big_boat_2();
glPopMatrix();

Tree(-460, -60, 1.15f);
Tree(-360, -41, 0.95f);
Tree(431, -188, 1.50f);
Human(-350, -100, 1.0f, 0.6f, 0.1f);
Human(-170, -95, 0.10f, 0.60f, 0.60f);
House();
Human(-300, -120, 0.2f, 0.4f, 0.8f);
Human(-270, -130, 1.0f, 0.2f, 0.2f);
Human(-150, -130, 1.0f, 0.4f, 0.7f);
Human(10, -230, 0.2f, 0.8f, 0.3f);
Human(40, -210, 0.65f, 0.35f, 0.80f);
Human(-30, -230, 1.0f, 0.6f, 0.1f);
Human(-10, -260, 0.90f, 0.75f, 0.20f);
Human(-321, -211, 0.55f, 0.80f, 0.95f);
Human((int)hUpX, (int)hUpY, 0.10f, 0.60f, 0.60f);

glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1100, 700);
    glutInitWindowPosition(250, 150);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutCreateWindow("Village Festival");
    init();
    playSound();
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);
    glutKeyboardFunc(handleKeypress);
    glutSpecialFunc(SpecialInput);

    glutMainLoop();
    return 0;
}
