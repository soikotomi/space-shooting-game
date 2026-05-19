#include <GL/glut.h>
#include <windows.h>
#include <mmsystem.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <cstdio>

#pragma comment(lib, "winmm.lib")

using namespace std;

struct Bullet {
    float x, y;
};

struct Enemy {
    float x, y;
    float speed;
};

struct Star {
    float x, y;
};

vector<Bullet> bullets;
vector<Enemy> enemies;
vector<Star> stars;

float planeX = 0;

int score = 0;
int health = 100;

bool gameOver = false;

bool moveLeft = false;
bool moveRight = false;

void drawText(float x, float y, const char* text) {

    glRasterPos2f(x, y);

    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

void initStars() {

    for (int i = 0;i < 100;i++) {

        Star s;

        s.x = rand() % 200 - 100;
        s.y = rand() % 200 - 100;

        stars.push_back(s);
    }
}

void drawStars() {

    glColor3f(1, 1, 1);

    glBegin(GL_POINTS);

    for (auto& s : stars)
        glVertex2f(s.x, s.y);

    glEnd();
}

void updateStars() {

    for (auto& s : stars) {

        s.y -= 0.4;

        if (s.y < -100)
            s.y = 100;
    }
}

void drawPlane() {

    glColor3f(0.2, 0.8, 1);

    // Plane body
    glBegin(GL_TRIANGLES);

    glVertex2f(planeX, -70);
    glVertex2f(planeX - 10, -95);
    glVertex2f(planeX + 10, -95);

    glEnd();

    // Cockpit
    glColor3f(1, 1, 1);

    glBegin(GL_TRIANGLES);

    glVertex2f(planeX, -75);
    glVertex2f(planeX - 3, -83);
    glVertex2f(planeX + 3, -83);

    glEnd();

    // Left wing
    glColor3f(0, 0.5, 1);

    glBegin(GL_TRIANGLES);

    glVertex2f(planeX - 18, -88);
    glVertex2f(planeX - 5, -84);
    glVertex2f(planeX - 5, -95);

    glEnd();

    // Right wing
    glBegin(GL_TRIANGLES);

    glVertex2f(planeX + 18, -88);
    glVertex2f(planeX + 5, -84);
    glVertex2f(planeX + 5, -95);

    glEnd();

    // Engine fire
    glColor3f(1, 0.5, 0);

    glBegin(GL_TRIANGLES);

    glVertex2f(planeX - 3, -95);
    glVertex2f(planeX + 3, -95);
    glVertex2f(planeX, -103);

    glEnd();
}

void drawBullets() {

    glColor3f(1, 1, 0);

    for (auto& b : bullets) {

        glBegin(GL_QUADS);

        glVertex2f(b.x - 1, b.y);
        glVertex2f(b.x + 1, b.y);
        glVertex2f(b.x + 1, b.y + 5);
        glVertex2f(b.x - 1, b.y + 5);

        glEnd();
    }
}

void drawEnemies() {

    for (auto& e : enemies) {

        glColor3f(1, 0, 0);

        // Enemy jet
        glBegin(GL_TRIANGLES);

        glVertex2f(e.x, e.y - 10);
        glVertex2f(e.x - 8, e.y + 8);
        glVertex2f(e.x + 8, e.y + 8);

        glEnd();

        // Wings
        glBegin(GL_TRIANGLES);

        glVertex2f(e.x - 15, e.y);
        glVertex2f(e.x - 3, e.y + 2);
        glVertex2f(e.x - 3, e.y + 10);

        glVertex2f(e.x + 15, e.y);
        glVertex2f(e.x + 3, e.y + 2);
        glVertex2f(e.x + 3, e.y + 10);

        glEnd();
    }
}

void drawHealthBar() {

    glColor3f(1, 0, 0);

    glBegin(GL_QUADS);

    glVertex2f(-95, 92);
    glVertex2f(-95 + health, 92);
    glVertex2f(-95 + health, 97);
    glVertex2f(-95, 97);

    glEnd();
}

void spawnEnemy() {

    Enemy e;

    e.x = rand() % 180 - 90;
    e.y = 100;
    e.speed = 0.5;

    enemies.push_back(e);
}

void collisionCheck() {

    for (int i = 0;i < bullets.size();i++) {

        for (int j = 0;j < enemies.size();j++) {

            if (abs(bullets[i].x - enemies[j].x) < 7 &&
                abs(bullets[i].y - enemies[j].y) < 7) {

                bullets.erase(bullets.begin() + i);
                enemies.erase(enemies.begin() + j);

                score += 10;

                return;
            }
        }
    }

    for (int i = 0;i < enemies.size();i++) {

        if (abs(planeX - enemies[i].x) < 10 &&
            abs(-88 - enemies[i].y) < 10) {

            health -= 10;

            enemies.erase(enemies.begin() + i);

            if (health <= 0)
                gameOver = true;

            return;
        }
    }
}

void update(int value) {

    if (gameOver) {
        glutPostRedisplay();
        return;
    }

    if (moveLeft && planeX > -85)
        planeX -= 1.8;

    if (moveRight && planeX < 85)
        planeX += 1.8;

    updateStars();

    for (auto& b : bullets)
        b.y += 3;

    for (auto& e : enemies)
        e.y -= e.speed;

    if (rand() % 100 < 3)
        spawnEnemy();

    collisionCheck();

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {

    if (key == 'a')
        moveLeft = true;

    if (key == 'd')
        moveRight = true;

    if (key == ' ') {

        Bullet b;

        b.x = planeX;
        b.y = -80;

        bullets.push_back(b);

        PlaySound(TEXT("fire.wav"), NULL,
            SND_ASYNC | SND_FILENAME);
    }
}

void keyboardUp(unsigned char key, int x, int y) {

    if (key == 'a')
        moveLeft = false;

    if (key == 'd')
        moveRight = false;
}

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    drawStars();

    drawPlane();

    drawBullets();

    drawEnemies();

    drawHealthBar();

    glColor3f(1, 1, 1);

    char scoreText[50];

    sprintf(scoreText, "Score: %d", score);

    drawText(-95, 82, scoreText);

    if (gameOver) {

        glColor3f(1, 0, 0);

        drawText(-15, 0, "GAME OVER");
    }

    glutSwapBuffers();
}

void init() {

    glClearColor(0, 0, 0, 1);

    glPointSize(2);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-100, 100, -100, 100);

    initStars();
}

int main(int argc, char** argv) {

    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000, 700);

    glutCreateWindow("Anime Space Shooter");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutKeyboardUpFunc(keyboardUp);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}