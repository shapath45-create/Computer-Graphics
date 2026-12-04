#include <windows.h>
#include <GL/glut.h>
#include <math.h>

// ======================= Gramer Drishyo =======================
// d chaple din, n chaple raat
// Up arrow   = surjo nambe, tarpor chand uthbe (din theke raat)
// Down arrow = chand nambe, tarpor surjo uthbe (raat theke din)
// Mouse left click = bristi shuru, right click = bristi bondho
// ===============================================================

int night = 0;                 // 0 = din, 1 = raat
int rain = 0;                  // 0 = bristi nai, 1 = bristi hocche
GLfloat rainPos = 0.0f;        // bristir fota kotota niche namlo

GLfloat position  = -0.6f;     // 1st nowka (bam theke dane jabe)
GLfloat position2 =  0.5f;     // 2nd nowka (dan theke bame jabe)
GLfloat speed  = 0.01f;
GLfloat speed2 = 0.008f;
GLfloat position3 = 0.2f;      // 3rd nowka (bam theke dane jabe)
GLfloat position4 = -0.2f;     // 4th nowka (dan theke bame jabe)
GLfloat speed3 = 0.006f;
GLfloat speed4 = 0.012f;

GLfloat cloudPos = 0.0f;       // megh
GLfloat wheelAngle = 0.0f;     // nagor dola ghurar angle
GLfloat fanAngle = 0.0f;       // biddut er ghurnon er pakhar angle

GLfloat sunY  = 0.72f;         // surjo kotota upore ache
GLfloat moonY = 0.72f;         // chand kotota upore ache
int change = 0;                // 0 = kichu hocche na, 1 = din theke raat hocche, 2 = raat theke din hocche


void update(int value) {
    // 1st nowka
    if (position > 1.3f)
        position = -1.3f;
    position += speed;

    // 2nd nowka
    if (position2 < -1.3f)
        position2 = 1.3f;
    position2 -= speed2;

    // 3rd nowka
    if (position3 > 1.3f)
        position3 = -1.3f;
    position3 += speed3;

    // 4th nowka
    if (position4 < -1.3f)
        position4 = 1.3f;
    position4 -= speed4;

    // megh aste aste dane jabe
    if (cloudPos > 2.0f)
        cloudPos = 0.0f;
    cloudPos += 0.002f;

    // nagor dola shudhu din e ghurbe, raate bondho
    if (night == 0)
        wheelAngle += 1.0f;

    // biddut er ghurnon shob shomoy ghurbe
    fanAngle += 6.0f;

    // bristir fota niche namche, 0.15 namle abar upore (fota gula 0.15 dure dure, tai bojha jay na)
    if (rain == 1) {
        rainPos -= 0.03f;
        if (rainPos < -0.15f)
            rainPos = 0.0f;
    }

    // din theke raat: age surjo pahar er pichone nambe, tarpor chand uthbe
    if (change == 1) {
        if (night == 0) {
            sunY -= 0.015f;            // surjo niche namche
            if (sunY < 0.35f) {        // surjo pahar er pichone lukiye gele-i raat
                night = 1;
                moonY = 0.4f;          // chand pahar er thik pichon theke uthbe
            }
        }
        else {
            moonY += 0.015f;           // chand upore uthche
            if (moonY > 0.72f) {
                moonY = 0.72f;
                change = 0;            // kaj shesh
            }
        }
    }

    // raat theke din: age chand nambe, tarpor surjo uthbe
    if (change == 2) {
        if (night == 1) {
            moonY -= 0.015f;           // chand niche namche
            if (moonY < 0.4f) {        // chand pahar er pichone lukiye gele-i din
                night = 0;
                sunY = 0.35f;          // surjo pahar er thik pichon theke uthbe
            }
        }
        else {
            sunY += 0.015f;            // surjo upore uthche
            if (sunY > 0.72f) {
                sunY = 0.72f;
                change = 0;            // kaj shesh
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}


// circle akar function (primitive GL_POLYGON)
// (cx, cy) = circle er majhkhan, r = radius
// window 800 x 500 (chowra beshi), tai x ke 0.625 diye gun korsi,
// na hole circle gol na hoye dim (oval) er moto lomba dekhabe
void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 360; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = r * cos(rad) * 0.625;
        float y = r * sin(rad);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

// shundor shada megh = 5 ta circle (bristi na thakle akashe urbe)
void drawCloud(float x, float y) {
    glColor3ub(255, 255, 255);
    drawCircle(x, y, 0.06f);
    drawCircle(x + 0.05f, y + 0.04f, 0.085f);
    drawCircle(x + 0.11f, y + 0.05f, 0.075f);
    drawCircle(x + 0.16f, y, 0.06f);
    drawCircle(x + 0.08f, y - 0.01f, 0.065f);
}

// bristir boro kalo megh = 4 ta boro circle (surjo/chand dheke dibe)
void drawRainCloud(float x, float y) {
    if (night == 0) glColor3ub(105, 110, 120);  // din e dhushor-kalo
    else            glColor3ub(40, 44, 55);     // raate aro kalo
    drawCircle(x, y, 0.13f);
    drawCircle(x + 0.1f, y + 0.06f, 0.16f);
    drawCircle(x + 0.2f, y, 0.13f);
    drawCircle(x + 0.1f, y - 0.04f, 0.12f);
}

// gach: 1 ta guri (quad) + 1 ta gol pata (circle)
// (x, y) = gacher nicher majhkhan, h = gacher uchcho
void drawTree(float x, float y, float h) {
    float w = h * 0.625f;      // x er dike jotota chowra hobe

    // guri
    if (night == 0) glColor3ub(122, 74, 36);
    else            glColor3ub(74, 45, 22);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.06f * w, y);
    glVertex2f(x + 0.06f * w, y);
    glVertex2f(x + 0.06f * w, y + 0.5f * h);
    glVertex2f(x - 0.06f * w, y + 0.5f * h);
    glEnd();

    // pata
    if (night == 0) glColor3ub(46, 139, 58);
    else            glColor3ub(23, 74, 30);
    drawCircle(x, y + 0.7f * h, 0.3f * h);
}

// manush: matha (circle) + jama (quad) + haat-pa (line) + haate ekta jhola (quad + line)
// (x, y) = payer nicher jayga, (r, g, b) = jamar rong
void drawPerson(float x, float y, int r, int g, int b) {
    // matha
    glColor3ub(34, 34, 34);
    drawCircle(x, y + 0.13f, 0.018f);

    // jama (upore ektu chikon, niche ektu chowra, panjabi er moto)
    glColor3ub(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x - 0.016f, y + 0.045f);
    glVertex2f(x + 0.016f, y + 0.045f);
    glVertex2f(x + 0.012f, y + 0.112f);
    glVertex2f(x - 0.012f, y + 0.112f);
    glEnd();

    // haat ar pa (line)
    glColor3ub(34, 34, 34);
    glBegin(GL_LINES);
    glVertex2f(x - 0.007f, y + 0.045f);  glVertex2f(x - 0.012f, y);          // bam pa
    glVertex2f(x + 0.007f, y + 0.045f);  glVertex2f(x + 0.012f, y);          // dan pa
    glVertex2f(x - 0.012f, y + 0.105f);  glVertex2f(x - 0.024f, y + 0.06f);  // bam haat
    glVertex2f(x + 0.012f, y + 0.105f);  glVertex2f(x + 0.026f, y + 0.064f); // dan haat
    glEnd();

    // jhola er dori (dan haat theke 2 ta line niche jhola porjonto)
    glColor3ub(120, 85, 40);
    glBegin(GL_LINES);
    glVertex2f(x + 0.026f, y + 0.064f);  glVertex2f(x + 0.019f, y + 0.045f);
    glVertex2f(x + 0.026f, y + 0.064f);  glVertex2f(x + 0.033f, y + 0.045f);
    glEnd();

    // jhola (pater bag er moto rong)
    glColor3ub(205, 170, 110);
    glBegin(GL_QUADS);
    glVertex2f(x + 0.016f, y + 0.012f);
    glVertex2f(x + 0.036f, y + 0.012f);
    glVertex2f(x + 0.036f, y + 0.045f);
    glVertex2f(x + 0.016f, y + 0.045f);
    glEnd();
}

// nowka: majher ongsho + dui matha upore utha + majhe ekta dag + upore gol chhoi
// (0, 0) er chardike akbo, pore glTranslatef diye nadabo
void drawBoat(int r, int g, int b) {
    glColor3ub(r, g, b);

    // nowkar majher ongsho
    glBegin(GL_QUADS);
    glVertex2f(-0.1f,   0.0f);
    glVertex2f( 0.1f,   0.0f);
    glVertex2f( 0.08f, -0.06f);
    glVertex2f(-0.08f, -0.06f);
    glEnd();

    // dui pasher matha (upore uthe ache)
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.1f, 0.0f);   glVertex2f(-0.14f, 0.03f);  glVertex2f(-0.08f, -0.06f);   // bam matha
    glVertex2f( 0.1f, 0.0f);   glVertex2f( 0.14f, 0.03f);  glVertex2f( 0.08f, -0.06f);   // dan matha
    glEnd();

    // nowkar gaye ekta halka dag
    glColor3ub(222, 184, 135);
    glBegin(GL_LINES);
    glVertex2f(-0.095f, -0.02f);
    glVertex2f( 0.095f, -0.02f);
    glEnd();

    // chhoi: chepta orddho circle (0 theke 180 degree)
    // chowra 0.06, uchcho 0.04, tai dekhte nowkar chhad er moto
    glColor3ub(201, 162, 107);
    glBegin(GL_POLYGON);
    for (int angle = 0; angle <= 180; angle++)
    {
        float rad = angle * 3.1416 / 180;
        float x = 0.06 * cos(rad);
        float y = 0.04 * sin(rad);
        glVertex2f(x, y);
    }
    glEnd();

    // chhoi er gaye 2 ta dag (bash er moto)
    glColor3ub(150, 110, 60);
    glBegin(GL_LINES);
    glVertex2f(-0.02f, 0.0f); glVertex2f(-0.02f, 0.037f);
    glVertex2f( 0.02f, 0.0f); glVertex2f( 0.02f, 0.037f);
    glEnd();
}


void display() {
    // ---------------- Akash ----------------
    if (night == 1)
        glClearColor(6.0f/255.0f, 13.0f/255.0f, 42.0f/255.0f, 1.0f);      // raate kalo-nil akash
    else if (rain == 1)
        glClearColor(150.0f/255.0f, 160.0f/255.0f, 170.0f/255.0f, 1.0f);   // bristir din e dhushor akash
    else
        glClearColor(135.0f/255.0f, 206.0f/255.0f, 235.0f/255.0f, 1.0f);   // din e nil akash
    glClear(GL_COLOR_BUFFER_BIT);

    if (night == 0) {
        // Surjo
        glColor3ub(255, 210, 58);
        drawCircle(0.725f, sunY, 0.12f);      // sunY bodlale surjo upore-niche jay

        // Shundor shada megh (shudhu bristi na thakle, glTranslatef diye aste aste urbe)
        // ek dol megh cloudPos e, arek dol thik 2.0 pichone (cloudPos - 2.0),
        // tai ek dol screen theke ber hoye gele arek dol dhuke pore, faka thake na
        if (rain == 0) {
            glPushMatrix();
            glTranslatef(cloudPos, 0.0f, 0.0f);
            drawCloud(-0.85f, 0.6f);
            drawCloud(-0.35f, 0.82f);
            drawCloud(0.15f, 0.62f);
            drawCloud(0.55f, 0.86f);
            glPopMatrix();

            glPushMatrix();
            glTranslatef(cloudPos - 2.0f, 0.0f, 0.0f);
            drawCloud(-0.85f, 0.6f);
            drawCloud(-0.35f, 0.82f);
            drawCloud(0.15f, 0.62f);
            drawCloud(0.55f, 0.86f);
            glPopMatrix();
        }
    }
    else {
        // Tara (37 ta chhoto circle, puro akash e chhitiye hate position diye bosano)
        glColor3ub(255, 255, 255);
        drawCircle(-0.97f, 0.91f, 0.008f);
        drawCircle(-0.93f, 0.73f, 0.006f);
        drawCircle(-0.94f, 0.59f, 0.006f);
        drawCircle(-1.01f, 0.44f, 0.006f);
        drawCircle(-1.01f, 0.26f, 0.008f);
        drawCircle(-0.77f, 0.99f, 0.006f);
        drawCircle(-0.81f, 0.75f, 0.006f);
        drawCircle(-0.74f, 0.66f, 0.006f);
        drawCircle(-0.62f, 0.9f, 0.008f);
        drawCircle(-0.6f, 0.82f, 0.006f);
        drawCircle(-0.61f, 0.62f, 0.006f);
        drawCircle(-0.35f, 0.94f, 0.006f);
        drawCircle(-0.41f, 0.79f, 0.008f);
        drawCircle(-0.39f, 0.59f, 0.006f);
        drawCircle(-0.34f, 0.46f, 0.006f);
        drawCircle(-0.16f, 0.92f, 0.006f);
        drawCircle(-0.12f, 0.73f, 0.008f);
        drawCircle(-0.2f, 0.64f, 0.006f);
        drawCircle(-0.24f, 0.44f, 0.006f);
        drawCircle(-0.25f, 0.29f, 0.006f);
        drawCircle(0.05f, 0.93f, 0.008f);
        drawCircle(0.03f, 0.79f, 0.006f);
        drawCircle(0.01f, 0.6f, 0.006f);
        drawCircle(0.05f, 0.49f, 0.006f);
        drawCircle(0.21f, 1.01f, 0.008f);
        drawCircle(0.24f, 0.75f, 0.006f);
        drawCircle(0.17f, 0.63f, 0.006f);
        drawCircle(0.12f, 0.44f, 0.006f);
        drawCircle(0.33f, 0.92f, 0.008f);
        drawCircle(0.36f, 0.82f, 0.006f);
        drawCircle(0.32f, 0.6f, 0.006f);
        drawCircle(0.39f, 0.49f, 0.006f);
        drawCircle(0.42f, 0.31f, 0.008f);
        drawCircle(0.55f, 1.0f, 0.006f);
        drawCircle(0.52f, 0.58f, 0.006f);
        drawCircle(0.53f, 0.44f, 0.006f);
        drawCircle(0.74f, 0.96f, 0.008f);

        // Chand
        glColor3ub(244, 241, 208);
        drawCircle(0.725f, moonY, 0.096f);    // moonY bodlale chand upore-niche jay
    }

    // ---------------- Bristir boro megh ----------------
    // surjo/chand akar pore aksi, tai megh gula surjo/chand ke dheke dey
    if (rain == 1) {
        drawRainCloud(-1.05f, 0.85f);
        drawRainCloud(-0.7f, 0.8f);
        drawRainCloud(-0.35f, 0.86f);
        drawRainCloud(0.0f, 0.8f);
        drawRainCloud(0.35f, 0.85f);
        drawRainCloud(0.62f, 0.72f);    // ei megh ta surjo/chand er thik upore
        drawRainCloud(0.85f, 0.85f);
    }

    // ---------------- Pichoner 3 ta pahar ----------------
    if (night == 0) glColor3ub(76, 153, 76);
    else            glColor3ub(26, 60, 30);
    glBegin(GL_TRIANGLES);
        glVertex2f(-1.15f, -0.064f);
        glVertex2f(-0.1f, -0.064f);
        glVertex2f(-0.625f, 0.52f);
    glEnd();
    if (night == 0) glColor3ub(56, 128, 56);
    else            glColor3ub(20, 48, 24);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.425f, -0.064f);
        glVertex2f(0.525f, -0.064f);
        glVertex2f(0.05f, 0.4f);
    glEnd();
    if (night == 0) glColor3ub(76, 153, 76);
    else            glColor3ub(26, 60, 30);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.25f, -0.064f);
        glVertex2f(1.2f, -0.064f);
        glVertex2f(0.725f, 0.56f);
    glEnd();

    // ---------------- Sobuj math ----------------
    if (night == 0) glColor3ub(108, 192, 74);
    else            glColor3ub(37, 69, 31);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.416f);
        glVertex2f(1.0f, -0.416f);
        glVertex2f(1.0f, -0.048f);
        glVertex2f(-1.0f, -0.048f);
    glEnd();

    // ---------------- Pichoner kichu gach (dure, tai chhoto) ----------------
    drawTree(-0.9f, -0.08f, 0.128f);
    drawTree(-0.525f, -0.08f, 0.12f);
    drawTree(-0.1f, -0.08f, 0.104f);
    drawTree(0.2f, -0.08f, 0.104f);
    drawTree(0.75f, -0.08f, 0.128f);
    drawTree(0.925f, -0.08f, 0.12f);

    // ---------------- Mati-r rasta ----------------
    // 7 ta chhoto quad joda diye, protita ektu bheke ar chikon hoye pahar er dike geche
    if (night == 0) glColor3ub(201, 162, 107);
    else            glColor3ub(90, 74, 51);
    glBegin(GL_QUADS);
        glVertex2f(-0.118f, -0.408f);
        glVertex2f(0.143f, -0.408f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.13f, -0.112f);
        glVertex2f(0.11f, -0.112f);
    glEnd();

    // rastar dui pasher dag
    if (night == 0) glColor3ub(168, 133, 80);
    else            glColor3ub(62, 51, 36);
    glBegin(GL_LINES);
        glVertex2f(-0.118f, -0.408f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(0.143f, -0.408f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(-0.11f, -0.36f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(0.1f, -0.36f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(-0.088f, -0.312f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(0.077f, -0.312f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(-0.052f, -0.264f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(0.073f, -0.264f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(-0.01f, -0.22f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.08f, -0.22f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.035f, -0.18f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.095f, -0.18f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.075f, -0.144f);
        glVertex2f(0.11f, -0.112f);
        glVertex2f(0.115f, -0.144f);
        glVertex2f(0.13f, -0.112f);
    glEnd();

    // ---------------- Nagor dola ----------------
    // stand (2 ta paa + nicher dondo)
    glColor3ub(85, 85, 85);
    glBegin(GL_QUADS);
        glVertex2f(0.246f, 0.152f);
        glVertex2f(0.254f, 0.152f);
        glVertex2f(0.199f, -0.104f);
        glVertex2f(0.191f, -0.104f);
        glVertex2f(0.246f, 0.152f);
        glVertex2f(0.254f, 0.152f);
        glVertex2f(0.309f, -0.104f);
        glVertex2f(0.301f, -0.104f);
        glVertex2f(0.183f, -0.098f);
        glVertex2f(0.317f, -0.098f);
        glVertex2f(0.317f, -0.11f);
        glVertex2f(0.183f, -0.11f);
    glEnd();

    // chaka: circle er dag (24 ta chhoto line) ar 8 ta dag majh theke
    // wheelAngle angle er shathe jog korle pura chaka ghure jay
    // (glRotatef dile chowra window te chaka dim er moto lomba hoye jay, tai cos/sin diye ghuraisi)
    if (night == 0) glColor3ub(192, 57, 43);
    else            glColor3ub(110, 35, 27);
    glBegin(GL_LINES);
    for (int j = 0; j < 360; j += 15) {
        float a1 = (j + wheelAngle) * 3.1416f / 180.0f;
        float a2 = (j + 15 + wheelAngle) * 3.1416f / 180.0f;
        glVertex2f(0.25f + 0.136f * 0.625f * cos(a1), 0.152f + 0.136f * sin(a1));
        glVertex2f(0.25f + 0.136f * 0.625f * cos(a2), 0.152f + 0.136f * sin(a2));
    }
    for (int j = 0; j < 360; j += 45) {
        float a = (j + wheelAngle) * 3.1416f / 180.0f;
        glVertex2f(0.25f, 0.152f);
        glVertex2f(0.25f + 0.136f * 0.625f * cos(a), 0.152f + 0.136f * sin(a));
    }
    glEnd();

    glColor3ub(51, 51, 51);
    drawCircle(0.25f, 0.152f, 0.012f);     // majher gol chakra

    // ---------------- Barir pichone 3 ta gach ----------------
    // ghor er age akle gach gula ghorer pichone thake
    drawTree(-0.75f, -0.192f, 0.224f);
    drawTree(-0.425f, -0.16f, 0.2f);
    drawTree(-0.175f, -0.152f, 0.16f);

    // ---------------- Durer chhoto ghor (nil chal) ----------------
    // deyal
    if (night == 0) glColor3ub(232, 199, 155);
    else            glColor3ub(160, 138, 108);
    glBegin(GL_QUADS);
        glVertex2f(-0.325f, -0.184f);
        glVertex2f(-0.205f, -0.184f);
        glVertex2f(-0.205f, -0.08f);
        glVertex2f(-0.325f, -0.08f);
    glEnd();
    // chal
    if (night == 0) glColor3ub(47, 111, 143);
    else            glColor3ub(23, 56, 72);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.337f, -0.088f);
        glVertex2f(-0.193f, -0.088f);
        glVertex2f(-0.265f, 0.001f);
    glEnd();
    // dorja
    if (night == 0) glColor3ub(107, 61, 31);
    else            glColor3ub(61, 35, 17);
    glBegin(GL_QUADS);
        glVertex2f(-0.277f, -0.184f);
        glVertex2f(-0.253f, -0.184f);
        glVertex2f(-0.253f, -0.122f);
        glVertex2f(-0.277f, -0.122f);
    glEnd();
    // 2 ta janala (din e nil, raate bati jole tai holud)
    if (night == 0) glColor3ub(93, 173, 226);
    else            glColor3ub(255, 216, 107);
    glBegin(GL_QUADS);
        glVertex2f(-0.313f, -0.137f);
        glVertex2f(-0.291f, -0.137f);
        glVertex2f(-0.291f, -0.106f);
        glVertex2f(-0.313f, -0.106f);
        glVertex2f(-0.239f, -0.137f);
        glVertex2f(-0.217f, -0.137f);
        glVertex2f(-0.217f, -0.106f);
        glVertex2f(-0.239f, -0.106f);
    glEnd();

    // ---------------- Kachher boro ghor (lal chal) ----------------
    // deyal
    if (night == 0) glColor3ub(241, 215, 168);
    else            glColor3ub(168, 148, 116);
    glBegin(GL_QUADS);
        glVertex2f(-0.7f, -0.352f);
        glVertex2f(-0.44f, -0.352f);
        glVertex2f(-0.44f, -0.12f);
        glVertex2f(-0.7f, -0.12f);
    glEnd();
    // chal
    if (night == 0) glColor3ub(192, 57, 43);
    else            glColor3ub(110, 35, 27);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.726f, -0.128f);
        glVertex2f(-0.414f, -0.128f);
        glVertex2f(-0.57f, 0.055f);
    glEnd();
    // dorja
    if (night == 0) glColor3ub(107, 61, 31);
    else            glColor3ub(61, 35, 17);
    glBegin(GL_QUADS);
        glVertex2f(-0.596f, -0.352f);
        glVertex2f(-0.544f, -0.352f);
        glVertex2f(-0.544f, -0.213f);
        glVertex2f(-0.596f, -0.213f);
    glEnd();
    // 2 ta janala (din e nil, raate bati jole tai holud)
    if (night == 0) glColor3ub(93, 173, 226);
    else            glColor3ub(255, 216, 107);
    glBegin(GL_QUADS);
        glVertex2f(-0.674f, -0.248f);
        glVertex2f(-0.627f, -0.248f);
        glVertex2f(-0.627f, -0.178f);
        glVertex2f(-0.674f, -0.178f);
        glVertex2f(-0.513f, -0.248f);
        glVertex2f(-0.466f, -0.248f);
        glVertex2f(-0.466f, -0.178f);
        glVertex2f(-0.513f, -0.178f);
    glEnd();

    // ---------------- Barir shamne 1 ta boro gach ----------------
    drawTree(-0.845f, -0.4f, 0.36f);

    // ---------------- Rastar dan pasher gach ----------------
    drawTree(0.37f, -0.2f, 0.12f);
    drawTree(0.925f, -0.384f, 0.2f);

    // ---------------- Biddut er ghurnon (ghorer pashe) ----------------
    // khuti
    if (night == 0) glColor3ub(232, 232, 232);
    else            glColor3ub(138, 143, 150);
    glBegin(GL_POLYGON);
        glVertex2f(-0.385f, -0.36f);
        glVertex2f(-0.365f, -0.36f);
        glVertex2f(-0.371f, 0.024f);
        glVertex2f(-0.379f, 0.024f);
    glEnd();
    // 3 ta pakha, ekta theke arekta 120 degree dure
    // protita pakha ekta chikon triangle: majher kache 2 ta point, ar dure 1 ta point
    if (night == 0) glColor3ub(244, 244, 244);
    else            glColor3ub(138, 143, 150);
    glBegin(GL_TRIANGLES);
    for (int j = 0; j < 360; j += 120) {
        float a = (j + fanAngle) * 3.1416f / 180.0f;            // pakhar dik
        float side = (j + fanAngle + 90) * 3.1416f / 180.0f;    // pakhar pash er dik
        glVertex2f(-0.375f + 0.012f * 0.625f * cos(side), 0.024f + 0.012f * sin(side));
        glVertex2f(-0.375f - 0.012f * 0.625f * cos(side), 0.024f - 0.012f * sin(side));
        glVertex2f(-0.375f + 0.152f * 0.625f * cos(a), 0.024f + 0.152f * sin(a));
    }
    glEnd();

    glColor3ub(153, 153, 153);
    drawCircle(-0.375f, 0.024f, 0.016f);    // majher gol chakra

    // ---------------- Dokan ----------------
    // deyal
    if (night == 0) glColor3ub(232, 213, 176);
    else            glColor3ub(110, 98, 80);
    glBegin(GL_QUADS);
        glVertex2f(0.438f, -0.32f);
        glVertex2f(0.762f, -0.32f);
        glVertex2f(0.762f, -0.088f);
        glVertex2f(0.438f, -0.088f);
    glEnd();
    // chal
    if (night == 0) glColor3ub(142, 90, 43);
    else            glColor3ub(61, 39, 22);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.413f, -0.096f);
        glVertex2f(0.788f, -0.096f);
        glVertex2f(0.6f, 0.024f);
    glEnd();

    if (night == 0) {
        // din e dokan khola: vitore kalo, 2 ta tak e rongin jinish, shamne counter
        glColor3ub(90, 61, 38);
        glBegin(GL_QUADS);
            glVertex2f(0.462f, -0.248f);
            glVertex2f(0.738f, -0.248f);
            glVertex2f(0.738f, -0.128f);
            glVertex2f(0.462f, -0.128f);
        glEnd();

        // tak (line)
        glColor3ub(138, 106, 74);
        glBegin(GL_LINES);
            glVertex2f(0.462f, -0.188f);
            glVertex2f(0.738f, -0.188f);
        glEnd();

        // uporer tak e 8 ta jinish (chhoto box)
        glBegin(GL_QUADS);
        glColor3ub(230, 38, 31);
        glVertex2f(0.475f, -0.18f);
        glVertex2f(0.498f, -0.18f);
        glVertex2f(0.498f, -0.14f);
        glVertex2f(0.475f, -0.14f);
        glColor3ub(255, 180, 0);
        glVertex2f(0.508f, -0.18f);
        glVertex2f(0.53f, -0.18f);
        glVertex2f(0.53f, -0.14f);
        glVertex2f(0.508f, -0.14f);
        glColor3ub(0, 160, 90);
        glVertex2f(0.54f, -0.18f);
        glVertex2f(0.562f, -0.18f);
        glVertex2f(0.562f, -0.14f);
        glVertex2f(0.54f, -0.14f);
        glColor3ub(10, 92, 255);
        glVertex2f(0.573f, -0.18f);
        glVertex2f(0.595f, -0.18f);
        glVertex2f(0.595f, -0.14f);
        glVertex2f(0.573f, -0.14f);
        glColor3ub(230, 38, 31);
        glVertex2f(0.605f, -0.18f);
        glVertex2f(0.627f, -0.18f);
        glVertex2f(0.627f, -0.14f);
        glVertex2f(0.605f, -0.14f);
        glColor3ub(255, 180, 0);
        glVertex2f(0.637f, -0.18f);
        glVertex2f(0.66f, -0.18f);
        glVertex2f(0.66f, -0.14f);
        glVertex2f(0.637f, -0.14f);
        glColor3ub(0, 160, 90);
        glVertex2f(0.67f, -0.18f);
        glVertex2f(0.692f, -0.18f);
        glVertex2f(0.692f, -0.14f);
        glVertex2f(0.67f, -0.14f);
        glColor3ub(10, 92, 255);
        glVertex2f(0.702f, -0.18f);
        glVertex2f(0.725f, -0.18f);
        glVertex2f(0.725f, -0.14f);
        glVertex2f(0.702f, -0.14f);
        glEnd();

        // nicher tak e 8 ta jinish (chhoto box)
        glBegin(GL_QUADS);
        glColor3ub(10, 92, 255);
        glVertex2f(0.475f, -0.24f);
        glVertex2f(0.498f, -0.24f);
        glVertex2f(0.498f, -0.2f);
        glVertex2f(0.475f, -0.2f);
        glColor3ub(230, 38, 31);
        glVertex2f(0.508f, -0.24f);
        glVertex2f(0.53f, -0.24f);
        glVertex2f(0.53f, -0.2f);
        glVertex2f(0.508f, -0.2f);
        glColor3ub(255, 180, 0);
        glVertex2f(0.54f, -0.24f);
        glVertex2f(0.562f, -0.24f);
        glVertex2f(0.562f, -0.2f);
        glVertex2f(0.54f, -0.2f);
        glColor3ub(0, 160, 90);
        glVertex2f(0.573f, -0.24f);
        glVertex2f(0.595f, -0.24f);
        glVertex2f(0.595f, -0.2f);
        glVertex2f(0.573f, -0.2f);
        glColor3ub(10, 92, 255);
        glVertex2f(0.605f, -0.24f);
        glVertex2f(0.627f, -0.24f);
        glVertex2f(0.627f, -0.2f);
        glVertex2f(0.605f, -0.2f);
        glColor3ub(230, 38, 31);
        glVertex2f(0.637f, -0.24f);
        glVertex2f(0.66f, -0.24f);
        glVertex2f(0.66f, -0.2f);
        glVertex2f(0.637f, -0.2f);
        glColor3ub(255, 180, 0);
        glVertex2f(0.67f, -0.24f);
        glVertex2f(0.692f, -0.24f);
        glVertex2f(0.692f, -0.2f);
        glVertex2f(0.67f, -0.2f);
        glColor3ub(0, 160, 90);
        glVertex2f(0.702f, -0.24f);
        glVertex2f(0.725f, -0.24f);
        glVertex2f(0.725f, -0.2f);
        glVertex2f(0.702f, -0.2f);
        glEnd();

        // counter
        glColor3ub(201, 142, 90);
        glBegin(GL_QUADS);
            glVertex2f(0.45f, -0.32f);
            glVertex2f(0.75f, -0.32f);
            glVertex2f(0.75f, -0.248f);
            glVertex2f(0.45f, -0.248f);
        glEnd();

    }
    else {
        // raate dokan bondho: shutter namano
        glColor3ub(91, 96, 104);
        glBegin(GL_QUADS);
            glVertex2f(0.462f, -0.32f);
            glVertex2f(0.738f, -0.32f);
            glVertex2f(0.738f, -0.128f);
            glVertex2f(0.462f, -0.128f);
        glEnd();
        glColor3ub(60, 64, 71);
        glBegin(GL_LINES);
            glVertex2f(0.462f, -0.148f);
            glVertex2f(0.738f, -0.148f);
            glVertex2f(0.462f, -0.168f);
            glVertex2f(0.738f, -0.168f);
            glVertex2f(0.462f, -0.188f);
            glVertex2f(0.738f, -0.188f);
            glVertex2f(0.462f, -0.208f);
            glVertex2f(0.738f, -0.208f);
            glVertex2f(0.462f, -0.228f);
            glVertex2f(0.738f, -0.228f);
            glVertex2f(0.462f, -0.248f);
            glVertex2f(0.738f, -0.248f);
            glVertex2f(0.462f, -0.268f);
            glVertex2f(0.738f, -0.268f);
            glVertex2f(0.462f, -0.288f);
            glVertex2f(0.738f, -0.288f);
            glVertex2f(0.462f, -0.308f);
            glVertex2f(0.738f, -0.308f);
        glEnd();
    }

    // ---------------- Nodi ----------------
    if (night == 0) glColor3ub(30, 144, 255);
    else            glColor3ub(10, 35, 80);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f(1.0f, -1.0f);
        glVertex2f(1.0f, -0.408f);
        glVertex2f(-1.0f, -0.408f);
    glEnd();

    // ---------------- 4 ta Nowka (2 ta dane jay, 2 ta bame jay) ----------------
    // 1st nowka (bam theke dane)
    glPushMatrix();
    glTranslatef(position, -0.5f, 0.0f);
    drawBoat(107, 61, 31);
    glPopMatrix();

    // 2nd nowka (dan theke bame)
    glPushMatrix();
    glTranslatef(position2, -0.64f, 0.0f);
    drawBoat(138, 90, 52);
    glPopMatrix();

    // 3rd nowka (bam theke dane)
    glPushMatrix();
    glTranslatef(position3, -0.78f, 0.0f);
    drawBoat(92, 64, 51);
    glPopMatrix();

    // 4th nowka (dan theke bame)
    glPushMatrix();
    glTranslatef(position4, -0.92f, 0.0f);
    drawBoat(120, 72, 40);
    glPopMatrix();

    // ---------------- Dokaner shamne 4 jon manush (shudhu din e) ----------------
    // sobar sheshe akchi, jate onno kichu manush er upore na pore
    if (night == 0) {
        drawPerson(0.48f,  -0.392f, 200, 50, 50);    // lal jama
        drawPerson(0.555f, -0.392f, 40, 90, 180);    // nil jama
        drawPerson(0.63f,  -0.392f, 230, 160, 30);   // holud jama
        drawPerson(0.705f, -0.392f, 40, 140, 70);    // sobuj jama
    }

    // ---------------- Bristi (mouse left click korle) ----------------
    // 2 ta loop: protita x e upor theke niche 0.15 dure dure chhoto bnaka line (fota)
    // 2nd loop e fota gula ektu sora, jate shob fota ek line e na thake
    // glTranslatef(0, rainPos) diye pura bristi niche namano hoy
    if (rain == 1) {
        if (night == 0) glColor3ub(220, 230, 255);
        else            glColor3ub(140, 150, 180);
        glPushMatrix();
        glTranslatef(0.0f, rainPos, 0.0f);
        glBegin(GL_LINES);
        for (float x = -1.0f; x < 1.05f; x += 0.1f) {
            for (float y = -1.0f; y < 1.2f; y += 0.15f) {
                glVertex2f(x, y);
                glVertex2f(x - 0.01f, y - 0.05f);
            }
        }
        for (float x = -0.95f; x < 1.05f; x += 0.1f) {
            for (float y = -0.925f; y < 1.2f; y += 0.15f) {
                glVertex2f(x, y);
                glVertex2f(x - 0.01f, y - 0.05f);
            }
        }
        glEnd();
        glPopMatrix();
    }

    glutSwapBuffers();
    glFlush();
}


// d chaple din, n chaple raat
void handleKeypress(unsigned char key, int x, int y) {
    switch (key) {
    case 'd':
        night = 0;   // din
        sunY = 0.72f;
        change = 0;
        break;
    case 'n':
        night = 1;   // raat
        moonY = 0.72f;
        change = 0;
        break;
    }
    glutPostRedisplay();
}

// Up arrow chaple din theke raat hobe (surjo nambe, chand uthbe)
// Down arrow chaple raat theke din hobe (chand nambe, surjo uthbe)
void SpecialInput(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP:
        if (night == 0)
            change = 1;
        break;
    case GLUT_KEY_DOWN:
        if (night == 1)
            change = 2;
        break;
    }
    glutPostRedisplay();
}

// Mouse left click korle bristi shuru, right click korle bristi bondho
void handleMouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        rain = 1;     // bristi shuru
    }
    if (button == GLUT_RIGHT_BUTTON) {
        rain = 0;     // bristi bondho
    }
    glutPostRedisplay();
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 500);
    glutInitWindowPosition(50, 50);
    glutCreateWindow("Gramer Drishyo");
    glutDisplayFunc(display);
    glutKeyboardFunc(handleKeypress);   // d ar n key er jonno
    glutSpecialFunc(SpecialInput);      // Up ar Down arrow key er jonno (din-raat)
    glutMouseFunc(handleMouse);         // mouse left ar right click er jonno (bristi)
    glutTimerFunc(50, update, 0);
    glutMainLoop();
    return 0;
}
