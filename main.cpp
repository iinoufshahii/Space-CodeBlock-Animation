#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/glut.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <cstdio>
#include <cstring>

// Constants for the number of various objects
const int numStars = 2000;
const int numAsteroids = 100;
const int numPlanets = 10;
const int numHoles = 7;

// Arrays to store properties of stars, black holes, and other objects
float starPositions[numStars][2];
float starSizes[numStars];
float starBrightness[numStars];
float holePositions[numHoles][2];
float holeSizes[numHoles];
float yOffset = 0.0f;
float rocketY = 0.0f;
float transitionOffset = 0.0f;

bool showIntro = true; // Variable to control the display of the introductory text
float textPosY = 0.0f; // Vertical position for the text animation
float textSize = 1.0f; // Size for the text animation
int elapsedTime = 0; // Elapsed time for the animation
bool moveText = false;

float spaceshipPosX = 300.0f;
float spaceshipPosY = 180.0f;
float moveSpeed = 10.0f; // Adjust this value to control the movement speed

bool launch = false; // Track if the spaceship is launching
bool gameOver = false; // True once the player runs out of lives
void HandleGameKeyDown(unsigned char key);

// Structs to define Asteroids, Planets, and Satellites
struct Asteroid {
    float x, y;
    float size;
    float speed;
    std::vector<float> vertices;
};

struct Planet {
    float x, y, z;
    float size;
    float rotationSpeed;
    float color[3];
};

struct Satellite {
    float x, y;
    float size;
    float rotation;
    float rotationSpeed;
    std::vector<float> vertices;
};

struct CosmicAlien {
    float x, y;
    float size;
};

const int numCosmicAliens = 2; // Number of cosmic aliens
CosmicAlien cosmicAliens[numCosmicAliens]; // Array to store cosmic aliens

// Arrays of asteroids, planets, and a single satellite
Asteroid asteroids[numAsteroids];
Planet planets[numPlanets];
Satellite satellite;

// Color definitions for planets
float colors[3][3] = {
    {0.823f, 0.411f, 0.125f},
    {0.545f, 0.353f, 0.169f},
    {0.690f, 0.188f, 0.376f}
};

// Function Declarations
void InitializeStars();
void InitializeHoles();
void InitializeAsteroids();
void InitializePlanets();
void InitializeSatellite();
void DrawStars();
void DrawAsteroids();
void DrawCircle(float cx, float cy, float r, int num_segments);
void DrawPlanets();
void DrawSatellite();
void DrawScenery();
void Timer(int value);
void Display();
void Initial();
void drawFilledSpaceship();
void drawOutlinedSpaceship();
void drawSpaceStation();
void EnemyShip(float offsetX, float offsetY);
void InitializeCosmicAliens();

// Initialize stars with random positions, sizes, and brightness
void InitializeStars() {
    for (int i = 0; i < numStars; ++i) {
        starPositions[i][0] = rand() % 600;
        starPositions[i][1] = 500 + rand() % 10000;
        starSizes[i] = (rand() % 3) + 1;
        starBrightness[i] = (rand() % 100) / 100.0f;
    }
}

// Initialize black holes with random positions and sizes
void InitializeHoles() {
    for (int i = 0; i < numHoles; ++i) {
        holePositions[i][0] = rand() % 600;
        holePositions[i][1] = rand() % 300;
        holeSizes[i] = (rand() % 30) + 20;
    }
}

// Initialize asteroids with random positions, sizes, speeds, and vertices
void InitializeAsteroids() {
    for (int i = 0; i < numAsteroids; ++i) {
        asteroids[i].x = rand() % 600;
        asteroids[i].y = 1800 + rand() % 10000;
        asteroids[i].size = (rand() % 20) + 10;
        asteroids[i].speed = (rand() % 3) + 1;

        int numVertices = (rand() % 5) + 3;
        for (int j = 0; j < numVertices; ++j) {
            float angle = 2.0f * 3.1415926f * j / numVertices;
            float distortion = (rand() % 50) / 100.0f + 0.5f;
            float x = asteroids[i].size * distortion * cosf(angle);
            float y = asteroids[i].size * distortion * sinf(angle);
            asteroids[i].vertices.push_back(x);
            asteroids[i].vertices.push_back(y);
        }
    }
}

// Initialize planets with random positions, sizes, rotation speeds, and colors
void InitializePlanets() {
    for (int i = 0; i < numPlanets; ++i) {
        planets[i].x = rand() % 600;
        planets[i].y = 1800 + rand() % 10000;
        planets[i].z = -50.0f - i * 50.0f;
        planets[i].size = (rand() % 30) + 30;
        planets[i].rotationSpeed = (rand() % 5) + 1;

        int colorIndex = rand() % 3;
        planets[i].color[0] = colors[colorIndex][0];
        planets[i].color[1] = colors[colorIndex][1];
        planets[i].color[2] = colors[colorIndex][2];
    }
}

// Initialize the satellite with predefined position, size, rotation, and vertices
void InitializeSatellite() {
    satellite.x = 500.0f;
    satellite.y = 710.0f;
    satellite.size = 30.0f;
    satellite.rotation = 0.0f;
    satellite.rotationSpeed = 0.1f;

    satellite.vertices.push_back(0.0f); satellite.vertices.push_back(0.0f);
    satellite.vertices.push_back(-20.0f); satellite.vertices.push_back(-10.0f);
    satellite.vertices.push_back(20.0f); satellite.vertices.push_back(-10.0f);
}

// Draw stars based on their positions, sizes, and brightness
void DrawStars() {
    for (int i = 0; i < numStars; ++i) {
        glColor3f(starBrightness[i], starBrightness[i], starBrightness[i]);
        glPointSize(starSizes[i]);
        glBegin(GL_POINTS);
        glVertex2f(starPositions[i][0], starPositions[i][1] - transitionOffset);
        glEnd();
    }
}

void InitializeCosmicAliens() {
    for (int i = 0; i < numCosmicAliens; ++i) {
        cosmicAliens[i].x = rand() % 800; // Random x-coordinate across the screen
        cosmicAliens[i].y = 600 + rand() % 3050; // Random y-coordinate above the screen
        cosmicAliens[i].size = (rand() % 50) + 50; // Random size between 50 and 100
    }
}

// Draw asteroids based on their vertices and positions
void DrawAsteroids() {
    for (int i = 0; i < numAsteroids; ++i) {
        glBegin(GL_POLYGON);
        for (size_t j = 0; j < asteroids[i].vertices.size(); j += 2) {
            float t = static_cast<float>(j) / asteroids[i].vertices.size();
            float r = 0.32f * t + 1.0f * (1 - t);
            float g = 0.32f * t + 1.0f * (1 - t);
            float b = 0.34f * t + 1.0f * (1 - t);
            glColor3f(r, g, b);
            glVertex2f(asteroids[i].x + asteroids[i].vertices[j], asteroids[i].y + asteroids[i].vertices[j + 1] - transitionOffset);
        }
        glEnd();
    }
}

// Draw a circle with given center, radius, and number of segments
void DrawCircle(float cx, float cy, float r, int num_segments) {
    glBegin(GL_POLYGON);
    for (int i = 0; i <= num_segments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(num_segments);
        float x = r * cosf(theta);
        float y = r * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}
void DrawCircle2(float cx, float cy, float r , int num_segments) {
    int numSegments = 100;
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(0.0f, 0.0f, 0.0f); // Center color (black)
    glVertex2f(cx, cy); // Center of circle
    for (int i = 0; i <= numSegments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(numSegments); // Angle
        float x = r * cosf(theta); // x component
        float y = r * sinf(theta); // y component
        glColor3f(0.15f, 0.0f, 0.0f); // Edge color (slightly lighter)
        glVertex2f(cx + x, cy + y); // Output vertex
    }
    glEnd();
}

// Draw planets based on their positions, sizes, and colors
void DrawPlanets() {
    const int numSegments = 1000;
    for (int i = 0; i < numPlanets; ++i) {
        float pitchShadowColor[3] = {0.0f, 0.0f, 0.0f};
        float shadowColor[3] = {
            planets[i].color[0] * 0.5f,
            planets[i].color[1] * 0.5f,
            planets[i].color[2] * 0.5f
        };

        glColor3fv(pitchShadowColor);
        DrawCircle(planets[i].x + planets[i].size * 0.15f, planets[i].y - planets[i].size * 0.15f - transitionOffset, planets[i].size / 2.0f, numSegments);
        glColor3fv(shadowColor);
        DrawCircle(planets[i].x + planets[i].size * 0.1f, planets[i].y - planets[i].size * 0.1f - transitionOffset, planets[i].size / 2.0f, numSegments);

        glColor3fv(planets[i].color);
        DrawCircle(planets[i].x, planets[i].y - transitionOffset, planets[i].size / 2.0f, numSegments);
    }
}

// Draw the satellite with its rotation and vertices
void DrawSatellite() {
    glPushMatrix();
    float scale = 10.0f;
    glScalef(scale, scale, 1.0f);
    glTranslatef(satellite.x / scale, (satellite.y - transitionOffset +3200.0f) / scale, 0.0f);
    glRotatef(satellite.rotation, 0.0f, 0.0f, 1.0f);

    float bodyWidth = 3.0f;
    float bodyLength = 6.0f;
    float tailWidth = 1.0f;
    float tailLength = 2.0f;

    // Draw the satellite's parts
    glBegin(GL_TRIANGLES);
    glColor3f(0.7f, 0.7f, 0.0f);
    float scaleFactor = 1.0f;
    glVertex2f(0.0f * scaleFactor, (bodyWidth / -0.5f) * scaleFactor);
    glVertex2f((-1.5f * tailWidth / 2.0f) * scaleFactor, (bodyWidth / 2.0f + 1.5f * tailLength) * scaleFactor);
    glVertex2f((1.5f * tailWidth / 2.0f) * scaleFactor, (bodyWidth / 2.0f + 1.5f * tailLength) * scaleFactor);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.4f, 0.4f, 0.4f);
    float circleRadius = 0.5f;
    int numSegments = 30;
    for (int i = 0; i <= numSegments; ++i) {
        float theta = static_cast<float>(i) / static_cast<float>(numSegments) * (2.0f * M_PI);
        float x = circleRadius * cos(theta);
        float y = bodyWidth / 2.0f + tailLength + circleRadius * sin(theta);
        glVertex2f(x, y);
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.7f, 0.7f);
    glVertex2f(-bodyLength / 2.0f, -bodyWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f, -bodyWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f, bodyWidth / 2.0f);
    glVertex2f(-bodyLength / 2.0f, bodyWidth / 2.0f);
    glEnd();

    glColor3f(0.8f, 0.0f, 0.0f);
    float headRadius = 1.5f;
    glBegin(GL_POLYGON);
    for (int i = 0; i <= numSegments; ++i) {
        float theta = static_cast<float>(i) / static_cast<float>(numSegments) * (M_PI);
        float x = headRadius * cos(theta);
        float y = -headRadius * sin(theta) - bodyWidth / 2.0f;
        glVertex2f(x, y);
    }
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.0f, 1.0f);
    float windowWidth = 0.5f;
    float windowHeight = 0.5f;
    float windowOffsetX = headRadius * 0.5f;
    float windowOffsetY = bodyWidth / 4.0f;

    glVertex2f(windowOffsetX - windowWidth / 2.0f, windowOffsetY - windowHeight / 2.0f);
    glVertex2f(windowOffsetX + windowWidth / 2.0f, windowOffsetY - windowHeight / 2.0f);
    glVertex2f(windowOffsetX + windowWidth / 2.0f, windowOffsetY + windowHeight / 2.0f);
    glVertex2f(windowOffsetX - windowWidth / 2.0f, windowOffsetY + windowHeight / 2.0f);
    float window2OffsetX = -headRadius * 0.5f;
    glVertex2f(window2OffsetX - windowWidth / 2.0f, windowOffsetY - windowHeight / 2.0f);
    glVertex2f(window2OffsetX + windowWidth / 2.0f, windowOffsetY - windowHeight / 2.0f);
    glVertex2f(window2OffsetX + windowWidth / 2.0f, windowOffsetY + windowHeight / 2.0f);
    glVertex2f(window2OffsetX - windowWidth / 2.0f, windowOffsetY + windowHeight / 2.0f);
    float window3OffsetY = -bodyWidth / 4.0f;
    glVertex2f(windowOffsetX - windowWidth / 2.0f, window3OffsetY - windowHeight / 2.0f);
    glVertex2f(windowOffsetX + windowWidth / 2.0f, window3OffsetY - windowHeight / 2.0f);
    glVertex2f(windowOffsetX + windowWidth / 2.0f, window3OffsetY + windowHeight / 2.0f);
    glVertex2f(windowOffsetX - windowWidth / 2.0f, window3OffsetY + windowHeight / 2.0f);
    glVertex2f(window2OffsetX - windowWidth / 2.0f, window3OffsetY - windowHeight / 2.0f);
    glVertex2f(window2OffsetX + windowWidth / 2.0f, window3OffsetY - windowHeight / 2.0f);
    glVertex2f(window2OffsetX + windowWidth / 2.0f, window3OffsetY + windowHeight / 2.0f);
    glVertex2f(window2OffsetX - windowWidth / 2.0f, window3OffsetY + windowHeight / 2.0f);
    float window5OffsetY = bodyWidth / -1.5f;
    glVertex2f(windowOffsetX - windowWidth / 2.0f, window5OffsetY - windowHeight / 2.0f);
    glVertex2f(windowOffsetX + windowWidth / 2.0f, window5OffsetY - windowHeight / 2.0f);
    glVertex2f(windowOffsetX + windowWidth / 2.0f, window5OffsetY + windowHeight / 2.0f);
    glVertex2f(windowOffsetX - windowWidth / 2.0f, window5OffsetY + windowHeight / 2.0f);
    glVertex2f(window2OffsetX - windowWidth / 2.0f, window5OffsetY - windowHeight / 2.0f);
    glVertex2f(window2OffsetX + windowWidth / 2.0f, window5OffsetY - windowHeight / 2.0f);
    glVertex2f(window2OffsetX + windowWidth / 2.0f, window5OffsetY + windowHeight / 2.0f);
    glVertex2f(window2OffsetX - windowWidth / 2.0f, window5OffsetY + windowHeight / 2.0f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.8f, 0.0f, 0.0f);
    float wingLength = 6.0f;
    float wingWidth = 1.0f;
    glVertex2f(-bodyLength / 2.0f - wingLength, -wingWidth / 2.0f);
    glVertex2f(-bodyLength / 2.0f, -wingWidth / 2.0f);
    glVertex2f(-bodyLength / 2.0f, wingWidth / 2.0f);
    glVertex2f(-bodyLength / 2.0f - wingLength, wingWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f, -wingWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f + wingLength, -wingWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f + wingLength, wingWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f, wingWidth / 2.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.4f, 0.4f, 0.4f);
    glVertex2f(-bodyLength / 2.0f, 0.0f);
    glVertex2f(-bodyLength / 2.0f - tailLength, -tailWidth / 2.0f);
    glVertex2f(-bodyLength / 2.0f - tailLength, tailWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f, 0.0f);
    glVertex2f(bodyLength / 2.0f + tailLength, -tailWidth / 2.0f);
    glVertex2f(bodyLength / 2.0f + tailLength, tailWidth / 2.0f);
    glEnd();

    glPopMatrix();
}

// Draw the space station with its orbit and parts
void drawSpaceStation() {
    static float orbitRadius = 230.0f;
    static float orbitSpeed = 0.05f;
    static float phaseOffset = 3.1415926f;

    float time = glutGet(GLUT_ELAPSED_TIME) * orbitSpeed * 0.001f;
    float spaceStationX = 300.0f + orbitRadius * cosf(time + phaseOffset);
    float spaceStationY = 650.0f + orbitRadius * sinf(time + phaseOffset);

    glBegin(GL_QUADS);
    glColor3f(0.8f, 0.8f, 0.8f);
    glVertex2f(spaceStationX - 20, spaceStationY + yOffset);
    glVertex2f(spaceStationX + 20, spaceStationY + yOffset);
    glVertex2f(spaceStationX + 20, spaceStationY + 40 + yOffset);
    glVertex2f(spaceStationX - 20, spaceStationY + 40 + yOffset);
    glEnd();

    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_QUADS);
    glVertex2f(spaceStationX - 10, spaceStationY + 10 + yOffset);
    glVertex2f(spaceStationX + 10, spaceStationY + 10 + yOffset);
    glVertex2f(spaceStationX + 10, spaceStationY + 30 + yOffset);
    glVertex2f(spaceStationX - 10, spaceStationY + 30 + yOffset);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(spaceStationX - 15, spaceStationY + 20 + yOffset);
    glVertex2f(spaceStationX - 5, spaceStationY + 20 + yOffset);
    glVertex2f(spaceStationX - 5, spaceStationY + 30 + yOffset);
    glVertex2f(spaceStationX - 15, spaceStationY + 30 + yOffset);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(spaceStationX + 5, spaceStationY + 20 + yOffset);
    glVertex2f(spaceStationX + 15, spaceStationY + 20 + yOffset);
    glVertex2f(spaceStationX + 15, spaceStationY + 30 + yOffset);
    glVertex2f(spaceStationX + 5, spaceStationY + 30 + yOffset);
    glEnd();

    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINES);
    glVertex2f(spaceStationX - 15, spaceStationY + 40 + yOffset);
    glVertex2f(spaceStationX - 15, spaceStationY + 50 + yOffset);
    glVertex2f(spaceStationX + 15, spaceStationY + 40 + yOffset);
    glVertex2f(spaceStationX + 15, spaceStationY + 50 + yOffset);
    glEnd();
}

// Draw an enemy ship with given offsets
void DrawEnemyShape();
void EnemyShip(float offsetX, float offsetY) {
    glPushMatrix();
    glTranslatef(200.0f + offsetX, 2500.0f + offsetY + yOffset, 0.0f);
    glScalef(1.0f / 3.0f, 1.0f / 3.0f, 1.0f);
    DrawEnemyShape();
    glPopMatrix();
}

// The enemy ship's shape in its own coordinates (about x 155-445, y 0-505,
// nose pointing down). EnemyShip() places and scales it; the game reuses it
// for the enemies that attack the player.
void DrawEnemyShape() {
    float radius;

    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_QUADS);
    glVertex2f(445, 305);
    glVertex2f(405, 305);
    glVertex2f(405, 505);
    glVertex2f(445, 505);
    glEnd();

    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_QUADS);
    glVertex2f(195, 305);
    glVertex2f(155, 305);
    glVertex2f(155, 505);
    glVertex2f(195, 505);
    glEnd();

    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_TRIANGLES);
    glVertex2f(250, 310);
    glVertex2f(350, 310);
    glVertex2f(300, 0);
    glEnd();

    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++) {
        radius = i * 3.142 / 180;
        glVertex2f(300 + 105 * cos(radius), 400 + 105 * sin(radius));
    }
    glEnd();

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++) {
        radius = i * 3.142 / 180;
        glVertex2f(300 + 95 * cos(radius), 400 + 95 * sin(radius));
    }
    glEnd();

    glColor3f(0.0, 1.0, 0.0);
    glBegin(GL_POLYGON);
    for(int i = 0; i < 360; i++) {
        radius = i * 3.142 / 180;
        glVertex2f(300 + 70 * cos(radius), 400 + 70 * sin(radius));
    }
    glEnd();

    glPointSize(6);
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_POINTS);
    glVertex2f(385.44, 400);
    glVertex2f(373.98, 442.72);
    glVertex2f(342.72, 473.98);
    glVertex2f(300, 485.44);
    glVertex2f(257.28, 473.98);
    glVertex2f(226.02, 442.72);
    glVertex2f(214.56, 400);
    glVertex2f(226.02, 357.28);
    glVertex2f(257.28, 326.02);
    glVertex2f(300, 314.56);
    glVertex2f(342.72, 326.02);
    glVertex2f(373.98, 357.28);
    glEnd();
}

// Draw the filled spaceship
void drawFilledSpaceship() {
    float baseX = spaceshipPosX;
    float baseY = spaceshipPosY;

    glBegin(GL_TRIANGLES);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(-15.0 + baseX, 75.0 + baseY);
    glVertex2f(0.0 + baseX, 150.0 + baseY);
    glVertex2f(15.0 + baseX, 75.0 + baseY);
    glEnd();

    glBegin(GL_QUADS);
    glColor4f(0.0, 1.0, 1.0, 1.0);
    glVertex2f(-15.0 + baseX, 75.0 + baseY);
    glVertex2f(15.0 + baseX, 75.0 + baseY);
    glVertex2f(15.0 + baseX, -90.0 + baseY);
    glVertex2f(-15.0 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(-15.0 + baseX, 70.0 + baseY);
    glVertex2f(-22.5 + baseX, 60.0 + baseY);
    glVertex2f(-22.5 + baseX, -45.0 + baseY);
    glVertex2f(-15.0 + baseX, -50.0 + baseY);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(15.0 + baseX, 70.0 + baseY);
    glVertex2f(22.5 + baseX, 60.0 + baseY);
    glVertex2f(22.5 + baseX, -45.0 + baseY);
    glVertex2f(15.0 + baseX, -50.0 + baseY);
    glEnd();

    glBegin(GL_POLYGON);
    glColor4f(0.0, 1.0, 1.0, 1.0);
    glVertex2f(-15.0 + baseX, -35.0 + baseY);
    glVertex2f(-45.0 + baseX, -55.0 + baseY);
    glVertex2f(-67.5 + baseX, -125.0 + baseY);
    glVertex2f(-30.0 + baseX, -90.0 + baseY);
    glVertex2f(-15.0 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_POLYGON);
    glColor4f(0.0, 1.0, 1.0, 1.0);
    glVertex2f(15.0 + baseX, -35.0 + baseY);
    glVertex2f(45.0 + baseX, -55.0 + baseY);
    glVertex2f(67.5 + baseX, -125.0 + baseY);
    glVertex2f(30.0 + baseX, -90.0 + baseY);
    glVertex2f(15.0 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(-15.0 + baseX, -90.0 + baseY);
    glVertex2f(15.0 + baseX, -90.0 + baseY);
    glVertex2f(10.5 + baseX, -110.0 + baseY);
    glVertex2f(-10.5 + baseX, -110.0 + baseY);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(-30.0 + baseX, -90.0 + baseY);
    glVertex2f(-37.5 + baseX, -96.0 + baseY);
    glVertex2f(-37.5 + baseX, -105.0 + baseY);
    glVertex2f(-30.0 + baseX, -105.0 + baseY);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(30.0 + baseX, -90.0 + baseY);
    glVertex2f(30.0 + baseX, -105.0 + baseY);
    glVertex2f(37.5 + baseX, -105.0 + baseY);
    glVertex2f(37.5 + baseX, -96.0 + baseY);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.0, 0.5, 1.0);
    glVertex2f(0.0 + baseX, -45.0 + baseY);
    glVertex2f(-2.5 + baseX, -90.0 + baseY);
    glVertex2f(0.0 + baseX, -50.0 + baseY);
    glVertex2f(2.5 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.0, 0.5, 1.0);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159f / 180;
        glVertex2f(7.5f * cos(theta) + baseX, 7.5f * sin(theta) + 60.0f + baseY);
    }
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.0, 0.0, 0.0);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159f / 180;
        glVertex2f(5.0f * cos(theta) + baseX, 5.0f * sin(theta) + 60.0f + baseY);
    }
    glEnd();
}

// Draw the outlined spaceship
void drawOutlinedSpaceship() {
   float baseX = spaceshipPosX;
    float baseY = spaceshipPosY;

    glBegin(GL_LINE_LOOP);
    glVertex2f(-15.0 + baseX, 75.0 + baseY);
    glVertex2f(0.0 + baseX, 150.0 + baseY);
    glVertex2f(15.0 + baseX, 75.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(-15.0 + baseX, 75.0 + baseY);
    glVertex2f(15.0 + baseX, 75.0 + baseY);
    glVertex2f(15.0 + baseX, -90.0 + baseY);
    glVertex2f(-15.0 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(-15.0 + baseX, 70.0 + baseY);
    glVertex2f(-22.5 + baseX, 60.0 + baseY);
    glVertex2f(-22.5 + baseX, -40.0 + baseY);
    glVertex2f(-15.0 + baseX, -35.0 + baseY);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(15.0 + baseX, 70.0 + baseY);
    glVertex2f(22.5 + baseX, 60.0 + baseY);
    glVertex2f(22.5 + baseX, -40.0 + baseY);
    glVertex2f(15.0 + baseX, -35.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(-15.0 + baseX, -35.0 + baseY);
    glVertex2f(-45.0 + baseX, -55.0 + baseY);
    glVertex2f(-67.5 + baseX, -125.0 + baseY);
    glVertex2f(-30.0 + baseX, -90.0 + baseY);
    glVertex2f(-15.0 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(15.0 + baseX, -35.0 + baseY);
    glVertex2f(45.0 + baseX, -55.0 + baseY);
    glVertex2f(67.5 + baseX, -125.0 + baseY);
    glVertex2f(30.0 + baseX, -90.0 + baseY);
    glVertex2f(15.0 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(-15.0 + baseX, -90.0 + baseY);
    glVertex2f(15.0 + baseX, -90.0 + baseY);
    glVertex2f(10.5 + baseX, -110.0 + baseY);
    glVertex2f(-10.5 + baseX, -110.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(-30.0 + baseX, -90.0 + baseY);
    glVertex2f(-37.5 + baseX, -96.0 + baseY);
    glVertex2f(-37.5 + baseX, -105.0 + baseY);
    glVertex2f(-30.0 + baseX, -105.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(30.0 + baseX, -90.0 + baseY);
    glVertex2f(30.0 + baseX, -105.0 + baseY);
    glVertex2f(37.5 + baseX, -105.0 + baseY);
    glVertex2f(37.5 + baseX, -96.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glVertex2f(0.0 + baseX, -45.0 + baseY);
    glVertex2f(-2.5 + baseX, -90.0 + baseY);
    glVertex2f(0.0 + baseX, -50.0 + baseY);
    glVertex2f(2.5 + baseX, -90.0 + baseY);
    glEnd();

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159f / 180;
        glVertex2f(7.5f * cos(theta) + baseX, 7.5f * sin(theta) + 60.0f + baseY);
    }
    glEnd();

    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159f / 180;
        glVertex2f(5.0f * cos(theta) + baseX, 5.0f * sin(theta) + 60.0f + baseY);
    }
    glEnd();
}

void DrawCosmicAliens() {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (int i = 0; i < numCosmicAliens; ++i) {
        // Pinkish cosmic alien color with transparency
        glColor4f(1.0f, 0.7f, 0.7f, 0.8f);

        glBegin(GL_POLYGON);
        // Example cosmic alien shape with curves, adjust vertices for more natural curves
        float radius = 30.0f; // Radius for rounded corners

        for (int angle = 0; angle <= 360; angle += 30) {
            float x = cosmicAliens[i].x + radius * cos(angle * 3.14159 / 180.0);
            float y = cosmicAliens[i].y + radius * sin(angle * 3.14159 / 180.0);
            // Apply some randomness to the radius for a more organic shape
            float randRadius = radius + (rand() % 10 - 5); // Adjust randomness as needed
            x = cosmicAliens[i].x + randRadius * cos(angle * 3.14159 / 180.0);
            y = cosmicAliens[i].y + randRadius * sin(angle * 3.14159 / 180.0);
            glVertex2f(x, y);
        }

        glEnd();

        // Draw eyes on the cosmic alien
        glColor4f(0.0f, 0.0f, 0.0f, 0.8f); // Black with transparency for eyes

        // Position of the first eye relative to the cosmic alien center
        float eyeRadius = 5.0f;
        float eyeOffsetX = 10.0f;
        float eyeOffsetY = 10.0f;

        glBegin(GL_POLYGON);
        for (int angle = 0; angle < 360; angle += 30) {
            float eyeX = cosmicAliens[i].x + eyeOffsetX + eyeRadius * cos(angle * 3.14159 / 180.0);
            float eyeY = cosmicAliens[i].y + eyeOffsetY + eyeRadius * sin(angle * 3.14159 / 180.0);
            glVertex2f(eyeX, eyeY);
        }
        glEnd();

        // Position of the second eye relative to the cosmic alien center
        float eyeOffsetX2 = -10.0f; // Adjust position for the second eye
        float eyeOffsetY2 = 10.0f; // Adjust position for the second eye

        glBegin(GL_POLYGON);
        for (int angle = 0; angle < 360; angle += 30) {
            float eyeX2 = cosmicAliens[i].x + eyeOffsetX2 + eyeRadius * cos(angle * 3.14159 / 180.0);
            float eyeY2 = cosmicAliens[i].y + eyeOffsetY2 + eyeRadius * sin(angle * 3.14159 / 180.0);
            glVertex2f(eyeX2, eyeY2);
        }
        glEnd();

        // Draw pupils for both eyes
        glColor4f(1.0f, 1.0f, 1.0f, 0.8f); // White with transparency for pupils

        // Position of the pupils relative to their respective eyes
        float pupilRadius = 2.0f;
        float pupilOffsetX = 0.0f;
        float pupilOffsetY = 0.5f;

        glBegin(GL_POLYGON);
        for (int angle = 0; angle < 360; angle += 30) {
            float pupilX = cosmicAliens[i].x + eyeOffsetX + pupilOffsetX + pupilRadius * cos(angle * 3.14159 / 180.0);
            float pupilY = cosmicAliens[i].y + eyeOffsetY + pupilOffsetY + pupilRadius * sin(angle * 3.14159 / 180.0);
            glVertex2f(pupilX, pupilY);
        }
        glEnd();

        glBegin(GL_POLYGON);
        for (int angle = 0; angle < 360; angle += 30) {
            float pupilX2 = cosmicAliens[i].x + eyeOffsetX2 + pupilOffsetX + pupilRadius * cos(angle * 3.14159 / 180.0);
            float pupilY2 = cosmicAliens[i].y + eyeOffsetY2 + pupilOffsetY + pupilRadius * sin(angle * 3.14159 / 180.0);
            glVertex2f(pupilX2, pupilY2);
        }
        glEnd();
    }

    glDisable(GL_BLEND);
}

float cosmicAlienSpeed = 0.5f; // Adjust the speed of cosmic alien movement
void UpdateCosmicAliens() {
    for (int i = 0; i < numCosmicAliens; ++i) {
        cosmicAliens[i].y -= cosmicAlienSpeed; // Move cosmic alien upwards
        // Reset cosmic alien position if it goes off the screen
        if (cosmicAliens[i].y + cosmicAliens[i].size < 0) {
            cosmicAliens[i].y = 600 + rand() % 200; // Reset above the screen
            cosmicAliens[i].x = rand() % 800; // Randomize x-coordinate
        }
    }
}

void HandleKeypress(unsigned char key, int x, int y) {
    switch (key) {
        case 'a': // Move left
        case 'A':
            spaceshipPosX -= moveSpeed;
            break;
        case 'd': // Move right
        case 'D':
            spaceshipPosX += moveSpeed;
            break;
        case 27: // Escape key to exit
            exit(0);
    }
    glutPostRedisplay(); // Redraw the scene with the updated position
    // Space launches once; it is ignored mid-flight and on the game-over screen
    if (key == ' ' && !launch && !gameOver) { // Spacebar pressed
        launch = true;
            spaceshipPosY+=2.0f;
    }
    HandleGameKeyDown(key);
}

// ---- Engine flame and exhaust trail --------------------------------------
// The flame flickers under the nozzle while the engine is on, and small
// puffs of exhaust drift down from it and fade away.
const int numExhaust = 60;
struct ExhaustPuff {
    float x, y;
    float size;
    float life; // 1 = just born, 0 = gone
};
ExhaustPuff exhaust[numExhaust];
int nextExhaust = 0;
float liftSpeed = 0.0f; // Grows during lift-off so the ship eases upward

// Spawn one puff at the nozzle (called every frame while launching)
void SpawnExhaust() {
    ExhaustPuff& p = exhaust[nextExhaust];
    p.x = spaceshipPosX + (rand() % 13 - 6);
    p.y = spaceshipPosY - 115.0f;
    p.size = 4.0f + rand() % 4;
    p.life = 1.0f;
    nextExhaust = (nextExhaust + 1) % numExhaust;
}

// Move puffs down, grow them and fade them out
void UpdateExhaust() {
    for (int i = 0; i < numExhaust; ++i) {
        if (exhaust[i].life <= 0.0f) continue;
        exhaust[i].y -= 4.0f;
        exhaust[i].x += (rand() % 3 - 1) * 0.5f;
        exhaust[i].size += 0.25f;
        exhaust[i].life -= 0.025f;
    }
}

void DrawFlameTrail() {
    if (!launch) return;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Exhaust puffs: warm orange that cools to grey as they fade
    for (int i = 0; i < numExhaust; ++i) {
        const ExhaustPuff& p = exhaust[i];
        if (p.life <= 0.0f) continue;
        glColor4f(0.6f + 0.4f * p.life, 0.4f * p.life + 0.3f, 0.3f, p.life * 0.6f);
        DrawCircle(p.x, p.y, p.size, 12);
    }

    float nozzleY = spaceshipPosY - 110.0f;
    float flicker = (rand() % 20);

    // Outer flame: red-orange, longer
    glBegin(GL_TRIANGLES);
    glColor4f(1.0f, 0.35f, 0.0f, 0.9f);
    glVertex2f(spaceshipPosX - 11.0f, nozzleY);
    glVertex2f(spaceshipPosX + 11.0f, nozzleY);
    glColor4f(1.0f, 0.1f, 0.0f, 0.0f);
    glVertex2f(spaceshipPosX, nozzleY - 55.0f - flicker);
    glEnd();

    // Inner flame: bright yellow-white core, shorter
    glBegin(GL_TRIANGLES);
    glColor4f(1.0f, 1.0f, 0.7f, 1.0f);
    glVertex2f(spaceshipPosX - 6.0f, nozzleY);
    glVertex2f(spaceshipPosX + 6.0f, nozzleY);
    glColor4f(1.0f, 0.8f, 0.0f, 0.0f);
    glVertex2f(spaceshipPosX, nozzleY - 30.0f - flicker * 0.5f);
    glEnd();

    glDisable(GL_BLEND);
}

// ---- Dodge game ----------------------------------------------------------
// Once the ship reaches cruising height, enemy ships dive from the top.
// Steer with A / D or the arrow keys to dodge them. Every enemy that gets
// past you scores a point; a hit costs a life. Lose all three and it is
// game over: press R to play again.
void displayRasterText(float x, float y, const char* text, void* font);

const float cruisingY = 400.0f;      // Where the ship flies during the game
const int maxEnemies = 6;
const int startLives = 3;
struct Enemy {
    float x, y;  // Centre of the ship on screen
    float speed;
    bool active;
};
Enemy enemies[maxEnemies];
int score = 0;
int bestScore = 0;
int lives = startLives;
int hitCooldown = 0;   // Frames of safety (and blinking) after a hit
int spawnTimer = 60;   // Frames until the next enemy appears
bool leftHeld = false, rightHeld = false;
bool demoMode = false; // Run with --demo and the ship flies itself
int demoFrames = 0;
int gameOverFrames = 0;

// Collision boxes that follow the drawn shapes, so a touch you can see is
// always a hit. Each box is an offset from the ship's or enemy's position:
// left, right, bottom, top.
struct Box { float l, r, b, t; };
// Ship: the tall body and nose, then the wide swept-back wings
const Box shipBoxes[] = { {-23.0f, 23.0f, -110.0f, 150.0f},
                          {-67.5f, 67.5f, -125.0f,  -45.0f} };
// Enemy (drawn at 1/3 scale): the ring and side pods, then the nose spike
const Box enemyBoxes[] = { {-48.0f, 48.0f,   8.0f,  78.0f},
                           {-17.0f, 17.0f, -90.0f,  13.0f} };

bool Touches(float ax, float ay, const Box& a, float bx, float by, const Box& b) {
    return ax + a.l < bx + b.r && ax + a.r > bx + b.l &&
           ay + a.b < by + b.t && ay + a.t > by + b.b;
}

bool ShipTouchesEnemy(float ex, float ey) {
    for (int s = 0; s < 2; ++s)
        for (int e = 0; e < 2; ++e)
            if (Touches(spaceshipPosX, spaceshipPosY, shipBoxes[s], ex, ey, enemyBoxes[e]))
                return true;
    return false;
}

void SpawnEnemy() {
    for (int i = 0; i < maxEnemies; ++i) {
        if (enemies[i].active) continue;
        enemies[i].active = true;
        enemies[i].x = 60.0f + rand() % 480;
        enemies[i].y = 900.0f;
        // Enemies get faster as the score climbs
        enemies[i].speed = 3.0f + (rand() % 20) / 10.0f + score * 0.08f;
        return;
    }
}

bool ShipVisible() {
    // Blink while recovering from a hit
    return hitCooldown == 0 || (hitCooldown / 6) % 2 == 0;
}

// The demo pilot: slide away from any enemy that is about to reach the ship
void DemoSteer() {
    leftHeld = rightHeld = false;
    float threatX = 0.0f;
    float closest = 1e9f;
    for (int i = 0; i < maxEnemies; ++i) {
        const Enemy& e = enemies[i];
        if (!e.active) continue;
        float ahead = e.y - spaceshipPosY;
        if (ahead < -150.0f || ahead > 550.0f) continue;
        // Wing tip (67.5) plus enemy pod (48) plus a little room
        if (fabsf(e.x - spaceshipPosX) > 130.0f) continue;
        if (ahead < closest) { closest = ahead; threatX = e.x; }
    }
    if (closest < 1e9f) {
        bool goLeft = threatX > spaceshipPosX;
        if (goLeft && spaceshipPosX < 110.0f) goLeft = false;
        if (!goLeft && spaceshipPosX > 490.0f) goLeft = true;
        if (goLeft) leftHeld = true; else rightHeld = true;
    } else if (spaceshipPosX < 260.0f) {
        rightHeld = true; // Drift back toward the middle
    } else if (spaceshipPosX > 340.0f) {
        leftHeld = true;
    }
}

void ResetGame() {
    yOffset = 0.0f;
    rocketY = 0.0f;
    transitionOffset = 0.0f;
    textPosY = 0.0f;
    textSize = 1.0f;
    elapsedTime = 0;
    spaceshipPosX = 300.0f;
    spaceshipPosY = 180.0f;
    launch = false;
    liftSpeed = 0.0f;
    for (int i = 0; i < numExhaust; ++i) exhaust[i].life = 0.0f;
    for (int i = 0; i < maxEnemies; ++i) enemies[i].active = false;
    // The initialisers add shape points, so clear the old ones first
    for (int i = 0; i < numAsteroids; ++i) asteroids[i].vertices.clear();
    satellite.vertices.clear();
    InitializeStars();
    InitializeHoles();
    InitializeAsteroids();
    InitializePlanets();
    InitializeSatellite();
    InitializeCosmicAliens();
    score = 0;
    lives = startLives;
    hitCooldown = 0;
    spawnTimer = 60;
    gameOver = false;
    gameOverFrames = 0;
    demoFrames = 0;
}

// Keep the endless flight going: anything that scrolls off the bottom is
// moved back above the top of the screen.
void WrapWorld() {
    for (int i = 0; i < numStars; ++i) {
        if (starPositions[i][1] - transitionOffset < -5.0f) starPositions[i][1] += 10000.0f;
    }
    for (int i = 0; i < numAsteroids; ++i) {
        if (asteroids[i].y - transitionOffset < -asteroids[i].size) {
            asteroids[i].y = transitionOffset + 820.0f + rand() % 2000;
            asteroids[i].x = rand() % 600;
        }
    }
    for (int i = 0; i < numPlanets; ++i) {
        if (planets[i].y - transitionOffset < -planets[i].size) {
            planets[i].y = transitionOffset + 850.0f + rand() % 3000;
            planets[i].x = rand() % 600;
        }
    }
}

// One game step, called by the timer every frame
void UpdateGame() {
    if (demoMode) {
        ++demoFrames;
        if (!launch && !gameOver && demoFrames == 90) launch = true;
        if (gameOver && gameOverFrames > 150) ResetGame();
        if (launch) DemoSteer();
    }
    if (gameOver) { ++gameOverFrames; return; }
    if (!launch) return;

    // Smooth steering while a key is held
    const float steerSpeed = 6.0f;
    if (leftHeld)  spaceshipPosX -= steerSpeed;
    if (rightHeld) spaceshipPosX += steerSpeed;
    if (spaceshipPosX < 40.0f)  spaceshipPosX = 40.0f;
    if (spaceshipPosX > 560.0f) spaceshipPosX = 560.0f;

    WrapWorld();
    if (spaceshipPosY < cruisingY) return; // Enemies wait until we are up

    if (hitCooldown > 0) --hitCooldown;
    if (--spawnTimer <= 0) {
        SpawnEnemy();
        int gap = 70 - score * 2;
        spawnTimer = gap < 25 ? 25 : gap;
    }

    for (int i = 0; i < maxEnemies; ++i) {
        Enemy& e = enemies[i];
        if (!e.active) continue;
        e.y -= e.speed;
        if (e.y < -120.0f) { // Dodged it
            e.active = false;
            ++score;
            if (score > bestScore) bestScore = score;
            continue;
        }
        // Every enemy you touch costs a life and is destroyed, even while the
        // ship is still blinking from the last hit, so nothing flies through
        if (ShipTouchesEnemy(e.x, e.y)) {
            e.active = false;
            --lives;
            hitCooldown = 90;
            if (lives <= 0) {
                gameOver = true;
                launch = false; // Stops the scrolling and the engine
                hitCooldown = 0; // Keep the ship visible on the game-over screen
            }
        }
    }
}

void HandleGameKeyDown(unsigned char key) {
    if (key == 'a' || key == 'A') leftHeld = true;
    if (key == 'd' || key == 'D') rightHeld = true;
    if ((key == 'r' || key == 'R') && gameOver) ResetGame();
}

void HandleKeyUp(unsigned char key, int x, int y) {
    if (key == 'a' || key == 'A') leftHeld = false;
    if (key == 'd' || key == 'D') rightHeld = false;
}

void HandleSpecialDown(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT) leftHeld = true;
    if (key == GLUT_KEY_RIGHT) rightHeld = true;
}

void HandleSpecialUp(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT) leftHeld = false;
    if (key == GLUT_KEY_RIGHT) rightHeld = false;
}

void DrawEnemies() {
    for (int i = 0; i < maxEnemies; ++i) {
        if (!enemies[i].active) continue;
        glPushMatrix();
        // The shape's centre is at about (300, 270) before the 1/3 scale
        glTranslatef(enemies[i].x - 100.0f, enemies[i].y - 90.0f, 0.0f);
        glScalef(1.0f / 3.0f, 1.0f / 3.0f, 1.0f);
        DrawEnemyShape();
        glPopMatrix();
    }
}

void DrawGameHUD() {
    char text[64];
    if (launch || gameOver) {
        glColor3f(1.0f, 1.0f, 1.0f);
        sprintf(text, "SCORE  %d", score);
        displayRasterText(15, 770, text, GLUT_BITMAP_HELVETICA_18);
        sprintf(text, "LIVES  %d", lives);
        displayRasterText(495, 770, text, GLUT_BITMAP_HELVETICA_18);
    } else {
        // Blinking prompt on the launch pad
        if ((glutGet(GLUT_ELAPSED_TIME) / 500) % 2 == 0) {
            glColor3f(1.0f, 1.0f, 1.0f);
            displayRasterText(205, 35, "Press SPACE to launch", GLUT_BITMAP_HELVETICA_18);
        }
    }

    if (gameOver) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.0f, 0.6f);
        glBegin(GL_QUADS);
        glVertex2f(0, 0); glVertex2f(600, 0); glVertex2f(600, 800); glVertex2f(0, 800);
        glEnd();
        glDisable(GL_BLEND);

        glColor3f(1.0f, 0.3f, 0.3f);
        displayRasterText(235, 470, "GAME OVER", GLUT_BITMAP_TIMES_ROMAN_24);
        glColor3f(1.0f, 1.0f, 1.0f);
        sprintf(text, "Score: %d     Best: %d", score, bestScore);
        displayRasterText(205, 420, text, GLUT_BITMAP_HELVETICA_18);
        glColor3f(1.0f, 1.0f, 0.0f);
        displayRasterText(210, 370, "Press R to play again", GLUT_BITMAP_HELVETICA_18);
    }
}

// Draw the entire scene
void DrawScenery() {
        float yOffset2 = -100.0f;  // Adjust this value to make the scenery float higher
        float yOffset3 = -400.45f;  // Adjust this value to lower the scenery


        //putple 1
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.0f, 0.4f);
    glVertex2f(0, 400 + yOffset2);
    glVertex2f(600, 400 + yOffset2);
    glColor3f(0.05f, 0.05f, 0.25f);
    glVertex2f(600, 600 + yOffset2);
    glVertex2f(0, 600 + yOffset2);
    glEnd();

    //purple 2
// Uniform purple color for the entire quad
glBegin(GL_QUADS);
glColor3f(0.2f, 0.0f, 0.4f);  // Purple color
glVertex2f(0, 400 + yOffset3);
glVertex2f(600, 400 + yOffset3);
glVertex2f(600, 700 + yOffset3);
glVertex2f(0, 700 + yOffset3);
glEnd();









// Black quad with larger gradient
glBegin(GL_QUADS);
glColor3f(0.05f, 0.05f, 0.25f);
glVertex2f(0, 600 + yOffset2);
glVertex2f(600, 600 + yOffset2);
glColor3f(0.0f, 0.0f, 0.0f);
glVertex2f(600, 1000 + yOffset2);  // Increased y-coordinate
glVertex2f(0, 1000 + yOffset2);  // Increased y-coordinate
glEnd();


    //red
    glBegin(GL_QUADS);
    glColor3f(0.1f, 0.1f, 0.1f);
    glVertex2f(0, 0 + yOffset);
    glVertex2f(600, 0 + yOffset);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(600, 400 + yOffset);
    glVertex2f(0, 400 + yOffset);
    glEnd();

    for (int i = 0; i < numHoles; ++i) {
        DrawCircle2(holePositions[i][0], holePositions[i][1] + yOffset, holeSizes[i], 50);
    }

    float moonRadius = 50.0f;
    float moonX = 450.0f;
    float moonY = 700.0f;

    glColor3f(0.0f, 0.0f, 0.0f);
    DrawCircle(moonX, moonY + yOffset, moonRadius, 100);

    // Blending must be on for the see-through glow to show.
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 1.0f, 1.0f, 0.5);
    glVertex2f(moonX, moonY + yOffset);
    int numSegments = 100;
    for (int i = 0; i <= numSegments; i++) {
        float theta = 2.0f * 3.1415926f * float(i) / float(numSegments);
        float x = moonRadius * cosf(theta);
        float y = moonRadius * sinf(theta);
        glColor4f(1.0f, 1.0f, 0.0f, 0.0f);
        glVertex2f(moonX + x, moonY + y + yOffset);
    }
    glEnd();
    glDisable(GL_BLEND);


//crater on the moon
glColor3f(0.5f, 0.5f, 0.0f);  // Light pink color
    DrawCircle(moonX - 20.0f, moonY + 20.0f + yOffset, 10.0f, 50);
    DrawCircle(moonX + 10.0f, moonY - 10.0f + yOffset, 8.0f, 50);
    DrawCircle(moonX + 25.0f, moonY + 15.0f + yOffset, 12.0f, 50);
    DrawCircle(moonX - 15.0f, moonY - 25.0f + yOffset, 7.0f, 50);

    drawSpaceStation();
    EnemyShip(0.0f, 100.0f);
    EnemyShip(100.0f, 400.0f);
    EnemyShip(-150.0f, -300.0f);


    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(50, 400 + yOffset);
    glVertex2f(200, 400 + yOffset);
    glVertex2f(125, 600 + yOffset);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.05f, 0.0f, 0.0f);
    glVertex2f(50, 400 + yOffset);
    glVertex2f(175, 400 + yOffset);
    glVertex2f(125, 600 + yOffset);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(200, 400 + yOffset);
    glVertex2f(350, 400 + yOffset);
    glVertex2f(275, 600 + yOffset);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.05f, 0.0f, 0.0f);
    glVertex2f(200, 400 + yOffset);
    glVertex2f(325, 400 + yOffset);
    glVertex2f(275, 600 + yOffset);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(150, 400 + yOffset);
    glVertex2f(300, 400 + yOffset);
    glVertex2f(225, 600 + yOffset);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.05f, 0.0f, 0.0f);
    glVertex2f(150, 400 + yOffset);
    glVertex2f(275, 400 + yOffset);
    glVertex2f(225, 600 + yOffset);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(300, 400 + yOffset);
    glVertex2f(450, 400 + yOffset);
    glVertex2f(375, 600 + yOffset);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.05f, 0.0f, 0.0f);
    glVertex2f(300, 400 + yOffset);
    glVertex2f(425, 400 + yOffset);
    glVertex2f(375, 600 + yOffset);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(0, 400 + yOffset);
    glVertex2f(100, 400 + yOffset);
    glVertex2f(50, 500 + yOffset);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.05f, 0.0f, 0.0f);
    glVertex2f(0, 400 + yOffset);
    glVertex2f(75, 400 + yOffset);
    glVertex2f(50, 500 + yOffset);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.25f, 0.0f, 0.0f);
    glVertex2f(400, 400 + yOffset);
    glVertex2f(500, 400 + yOffset);
    glVertex2f(450, 550 + yOffset);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.05f, 0.0f, 0.0f);
    glVertex2f(400, 400 + yOffset);
    glVertex2f(475, 400 + yOffset);
    glVertex2f(450, 550 + yOffset);
    glEnd();

    DrawFlameTrail(); // Behind the ship, so the ship sits on top of the flame
    if (ShipVisible()) { // Blinks after being hit
    drawFilledSpaceship();
    drawOutlinedSpaceship();
    }

    glFlush();
}

// Timer function to update the scene
void Timer(int value) {

    UpdateGame(); // Steering, enemies, hits and score

    if (launch) {
        //spaceshipPosY += 5.0f; // Adjust speed as needed
        // Lift the ship off the ground up to cruising height, then hold it
        // there while the world scrolls past.
        const float cruisingHeight = 400.0f;
        if (spaceshipPosY < cruisingHeight) {
            // Start slow and speed up, like a real lift-off
            if (liftSpeed < 4.0f) liftSpeed += 0.06f;
            spaceshipPosY += liftSpeed;
            if (spaceshipPosY > cruisingHeight) spaceshipPosY = cruisingHeight;
        }
        SpawnExhaust();
        UpdateExhaust();
        for (int i = 0; i < numStars; ++i) {
        starBrightness[i] += ((rand() % 100) / 5000.0f) - 0.01f;
        if (starBrightness[i] < 0.5f) starBrightness[i] = 0.5f;
        if (starBrightness[i] > 1.0f) starBrightness[i] = 1.0f;

        starSizes[i] += ((rand() % 100) / 500.0f) - 0.1f;
        if (starSizes[i] < 1.0f) starSizes[i] = 1.0f;
        if (starSizes[i] > 3.0f) starSizes[i] = 3.0f;
    }

    yOffset -= 5.0f;
    rocketY += 5.0f;
    transitionOffset += 5.0f;

    for (int i = 0; i < numAsteroids; ++i) {
        asteroids[i].y -= asteroids[i].speed;
        if (asteroids[i].y < -asteroids[i].size) {
            asteroids[i].y = 800;
            asteroids[i].x = rand() % 600;
            asteroids[i].size = (rand() % 20) + 10;
            asteroids[i].speed = (rand() % 3) + 1;

            asteroids[i].vertices.clear();
            int numVertices = (rand() % 5) + 3;
            for (int j = 0; j < numVertices; ++j) {
                float angle = 2.0f * 3.1415926f * j / numVertices;
                float distortion = (rand() % 50) / 100.0f + 0.5f;
                float x = asteroids[i].size * distortion * cosf(angle);
                float y = asteroids[i].size * distortion * sinf(angle);
                asteroids[i].vertices.push_back(x);
                asteroids[i].vertices.push_back(y);
            }
        }
    }

    for (int i = 0; i < numPlanets; ++i) {
        planets[i].y -= 1.0f;
        if (planets[i].y < -planets[i].size) {
            planets[i].y = 800 + rand() % 400;
            planets[i].x = rand() % 600;
            planets[i].size = (rand() % 30) + 20;
            planets[i].rotationSpeed = (rand() % 5) + 1;

            int colorIndex = rand() % 3;
            planets[i].color[0] = colors[colorIndex][0];
            planets[i].color[1] = colors[colorIndex][1];
            planets[i].color[2] = colors[colorIndex][2];
        }
    }

    for (int i = 0; i < numCosmicAliens; ++i) {
        cosmicAliens[i].y -= 1.0f;
        if (cosmicAliens[i].y < -cosmicAliens[i].size) {
            cosmicAliens[i].y = 800 + rand() % 2400;
            cosmicAliens[i].x = rand() % 600;
            cosmicAliens[i].size = (rand() % 50) + 30;
        }
    }

    satellite.rotation += satellite.rotationSpeed;
    if (satellite.rotation >= 360.0f) {
        satellite.rotation -= 360.0f;
    }
        if (spaceshipPosY > 800) {
            launch = false; // Reset launch state
            // Switch to new scene
            glutDisplayFunc(Display);
            // The timer is already running (it re-arms itself below), so
            // starting a second one here would double the animation speed.
        }
    }

        elapsedTime += 15;
   if (elapsedTime >= 8) { // Change this from 10000 to 5000
    textPosY += 2.0f; // Move text upwards after 5 seconds

    glutPostRedisplay();
    glutTimerFunc(16, Timer, 0);
}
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
// Display function to render the scene
void Display() {
    glClear(GL_COLOR_BUFFER_BIT);
    DrawScenery();
    DrawStars();
    DrawAsteroids();
    DrawPlanets();
    DrawSatellite();
    DrawCosmicAliens();
    DrawEnemies();

      if (showIntro) {
if (moveText) {
            textPosY += 2.0f; // Move text upwards
        }

        glPushMatrix();
        glTranslatef(0, textPosY, 0); // Apply vertical translation for the animation

        glColor3f(1.0, 1.0, 1.0); // White color
        displayRasterText(240, 500, "GRAPHIC ANIMATION", GLUT_BITMAP_HELVETICA_18);

        glColor3f(1.0, 1.0, 1.0); // White color
        displayRasterText(260, 400, "MMD2205", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(0.0, 1.0, 1.0); // Cyan color
        displayStrokeText(25, 250, 0.3f, "SPACE EXPLORATION");

        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(126, 90, "Riqkesh", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(236, 90, "Odilon", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(333, 90, "Razan", GLUT_BITMAP_TIMES_ROMAN_24);

        glColor3f(1.0, 1.0, 0.0); // Yellow color
        displayRasterText(424, 90, "Nouf", GLUT_BITMAP_TIMES_ROMAN_24);

        glPopMatrix();


        elapsedTime += 15;
   if (elapsedTime >= 3000) { // Change this from 10000 to 5000
    textPosY += 2.0f; // Move text upwards after 5 seconds
    textSize += 0.01f; // Increase text size
}
    }

    DrawGameHUD(); // Score, lives, prompts and the game-over screen

    // Show the finished frame every time, not only while the intro is on.
    glFlush();
    glutSwapBuffers(); // Use double buffering
}
// Initialization function to set up OpenGL
void Initial() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 600, 0, 800);
    InitializeStars();
    InitializeHoles();
    InitializeAsteroids();
    InitializePlanets();
    InitializeSatellite();
    InitializeCosmicAliens();
}

// Keep the 600 x 800 scene at its real shape in any window size.
// The scene is centred and the spare space on the sides stays black.
void Reshape(int width, int height) {
    const float sceneAspect = 600.0f / 800.0f;
    int viewW = width;
    int viewH = static_cast<int>(width / sceneAspect);
    if (viewH > height) {
        viewH = height;
        viewW = static_cast<int>(height * sceneAspect);
    }
    glViewport((width - viewW) / 2, (height - viewH) / 2, viewW, viewH);
}

int main(int argc, char** argv) {
    srand(static_cast<unsigned>(time(0)));
    glutInit(&argc, argv);
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--demo") == 0) demoMode = true; // Ship flies itself
    }
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); // Enable double buffering
    glutInitWindowSize(1300, 800);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Spaceship Launch to Space");
    Initial();
    glutDisplayFunc(Display);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(HandleKeypress);
    glutKeyboardUpFunc(HandleKeyUp);
    glutSpecialFunc(HandleSpecialDown);
    glutSpecialUpFunc(HandleSpecialUp);
    glutIgnoreKeyRepeat(1); // Held keys steer smoothly instead of repeating
    glutTimerFunc(0, Timer, 0);
    glutMainLoop();
    return 0;
}
