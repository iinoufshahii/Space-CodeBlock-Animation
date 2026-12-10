#include <windows.h>
#include <GL/glut.h> // GLUT, includes glu.h and gl.h
#include <vector>
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()
#include <cmath>     // For cosf and sinf

bool showIntro = true; // Variable to control the display of the introductory text
float textPosY = 0.0f; // Vertical position for the text animation
float textSize = 1.0f; // Size for the text animation
int elapsedTime = 0; // Elapsed time for the animation

const int numStars = 500; // Number of stars
const int numAsteroids = 10; // Number of asteroids

float starPositions[numStars][2]; // Array to store star positions
float starSizes[numStars]; // Array to store star sizes
float starBrightness[numStars]; // Array to store star brightness

struct Asteroid {
    float x, y;
    float size;
    float speed;
    std::vector<float> vertices; // Store vertices for custom shapes
};

Asteroid asteroids[numAsteroids]; // Array to store asteroids

void InitializeStars() {
    for (int i = 0; i < numStars; ++i) {
        if (rand() % 2 == 0) {
            starPositions[i][0] = rand() % 800; // x-coordinate for left area
        } else {
            starPositions[i][0] = 400 + rand() % 800; // x-coordinate for right area
        }
        starPositions[i][1] = rand() % 800; // y-coordinate between 0 and 800
        starSizes[i] = (rand() % 3) + 1; // Random size between 1 and 3
        starBrightness[i] = (rand() % 100) / 100.0f; // Random brightness between 0 and 1
    }
}

void InitializeAsteroids() {
    for (int i = 0; i < numAsteroids; ++i) {
        if (rand() % 2 == 0) {
            asteroids[i].x = rand() % 200; // x-coordinate for left area
        } else {
            asteroids[i].x = 400 + rand() % 200; // x-coordinate for right area
        }
        asteroids[i].y = rand() % 800; // y-coordinate between 0 and 800
        asteroids[i].size = (rand() % 20) + 10; // Random size between 10 and 30
        asteroids[i].speed = (rand() % 3) + 1; // Random speed between 1 and 3

        int numVertices = (rand() % 5) + 3; // Between 3 and 7 vertices
        for (int j = 0; j < numVertices; ++j) {
            float angle = 2.0f * 3.1415926f * j / numVertices;
            float distortion = (rand() % 50) / 100.0f + 0.5f; // Random distortion factor
            float x = asteroids[i].size * distortion * cosf(angle);
            float y = asteroids[i].size * distortion * sinf(angle);
            asteroids[i].vertices.push_back(x);
            asteroids[i].vertices.push_back(y);
        }
    }
}

void DrawStars() {
    for (int i = 0; i < numStars; ++i) {
        glColor3f(starBrightness[i], starBrightness[i], starBrightness[i]); // Adjust brightness
        glPointSize(starSizes[i]); // Adjust size
        glBegin(GL_POINTS);
        glVertex2f(starPositions[i][0], starPositions[i][1]); // Fixed star positions
        glEnd();
    }
}

void DrawAsteroids() {
    for (int i = 0; i < numAsteroids; ++i) {
        glBegin(GL_POLYGON);
        for (size_t j = 0; j < asteroids[i].vertices.size(); j += 2) {
            float t = static_cast<float>(j) / asteroids[i].vertices.size();
            float r = 0.32f * t + 1.0f * (1 - t);
            float g = 0.32f * t + 1.0f * (1 - t);
            float b = 0.34f * t + 1.0f * (1 - t);
            glColor3f(r, g, b);
            glVertex2f(asteroids[i].x + asteroids[i].vertices[j], asteroids[i].y + asteroids[i].vertices[j + 1]);
        }
        glEnd();
    }
}

void drawBackground() {
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.0f, 0.4f); // Dark purple
    glVertex2f(0, 0);
    glVertex2f(600, 0);
    glColor3f(0.05f, 0.05f, 0.25f); // Dark blue
    glVertex2f(600, 400);
    glVertex2f(0, 400);

    glColor3f(0.05f, 0.05f, 0.25f); // Dark blue
    glVertex2f(0, 400);
    glVertex2f(600, 400);
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glVertex2f(600, 800);
    glVertex2f(0, 800);
    glEnd();
}

void myinit(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glColor3f(1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 800);
    InitializeStars(); // Initialize the star positions, sizes, and brightness
    InitializeAsteroids(); // Initialize the asteroid positions, sizes, and speeds
}

void displayRasterText(float x, float y, const char* text, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; ++c) {
        glutBitmapCharacter(font, *c);
    }
}

void displayStrokeText(float x, float y, float scale, const char* text) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(scale, scale, scale);
    for (const char* c = text; *c != '\0'; ++c) {
        glutStrokeCharacter(GLUT_STROKE_MONO_ROMAN, *c);
    }
    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawBackground(); // Draw the background gradient
    DrawStars();      // Draw the stars
    DrawAsteroids();  // Draw the asteroids

    if (showIntro) {
        glPushMatrix();
        glTranslatef(0, textPosY, 0); // Apply vertical translation for the animation

        glColor3f(1.0, 1.0, 1.0); // White color
        displayRasterText(240, 700, "GRAPHIC ANIMATION", GLUT_BITMAP_HELVETICA_18);

        glColor3f(1.0, 1.0, 1.0); // White color
        displayRasterText(260, 600, "MMD2205", GLUT_BITMAP_TIMES_ROMAN_24);

       glColor3f(0.0, 1.0, 1.0); // Cyan color
        displayStrokeText(25, 450, 0.3f, "SPACE EXPLORATION");



        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(200, 200, "Riqkesh", GLUT_BITMAP_TIMES_ROMAN_24);


        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(250, 200, "Odilon", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(300, 200, "Razan", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(350, 200, "Nouf", GLUT_BITMAP_TIMES_ROMAN_24);

        glPopMatrix();
    }

    glFlush();
}






void Timer(int value) {
    for (int i = 0; i < numStars; ++i) {
        starBrightness[i] += ((rand() % 100) / 5000.0f) - 0.01f; // Randomly change brightness
        if (starBrightness[i] < 0.5f) starBrightness[i] = 0.5f;
        if (starBrightness[i] > 1.0f) starBrightness[i] = 1.0f;

        starSizes[i] += ((rand() % 100) / 500.0f) - 0.1f; // Randomly change size
        if (starSizes[i] < 1.0f) starSizes[i] = 1.0f;
        if (starSizes[i] > 3.0f) starSizes[i] = 3.0f;

        starPositions[i][1] -= 1.0f; // Move stars downwards
        if (starPositions[i][1] < -starSizes[i]) { // Wrap around the screen
            starPositions[i][1] = 800 + rand() % 100; // Reset to the top of the screen
            if (rand() % 2 == 0) {
                starPositions[i][0] = rand() % 800; // x-coordinate for left area
            } else {
                starPositions[i][0] = 400 + rand() % 800; // x-coordinate for right area
            }
        }
    }

    for (int i = 0; i < numAsteroids; ++i) {
        asteroids[i].y -= asteroids[i].speed; // Move the asteroids upwards
        if (asteroids[i].y < -asteroids[i].size) { // Wrap around the screen
            asteroids[i].y = 800;
            if (rand() % 2 == 0) {
                asteroids[i].x = rand() % 200; // x-coordinate for left area
            } else {
                asteroids[i].x = 400 + rand() % 200; // x-coordinate for right area
            }
            asteroids[i].size = (rand() % 20) + 10;
            asteroids[i].speed = (rand() % 3) + 1;

            asteroids[i].vertices.clear();
            int numVertices = (rand() % 5) + 3; // Between 3 and 7 vertices
            for (int j = 0; j < numVertices; ++j) {
                float angle = 2.0f * 3.1415926f * j / numVertices;
                float distortion = (rand() % 50) / 100.0f + 0.5f; // Random distortion factor
                float x = asteroids[i].size * distortion * cosf(angle);
                float y = asteroids[i].size * distortion * sinf(angle);
                asteroids[i].vertices.push_back(x);
                asteroids[i].vertices.push_back(y);
            }
        }
    }

    elapsedTime += 15;
   if (elapsedTime >= 3000) { // Change this from 10000 to 5000
    textPosY += 2.0f; // Move text upwards after 5 seconds
    textSize += 0.01f; // Increase text size
}

    glutPostRedisplay();
    glutTimerFunc(15, Timer, 0); // roughly 10 times per second
}

int main(int argc, char** argv) {
    srand(static_cast<unsigned>(time(0))); // Initialize random seed
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(1300, 800);
    glutCreateWindow("Background with Stars, Asteroids and Introductory Text");
    myinit();
    glutDisplayFunc(display);
    glutTimerFunc(0, Timer, 0); // Start the timer
    glutMainLoop();
    return 0;
}
