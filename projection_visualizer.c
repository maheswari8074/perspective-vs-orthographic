#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#ifdef _WIN32
  #include <GL/glut.h>
#else
  #include <GL/glut.h>
#endif

/* Globals for view control */
int win_w = 900, win_h = 600;
float angleX = 20.0f, angleY = -30.0f;   /* rotation */
float zoom = 1.0f;                       /* zoom factor*/
int use_perspective = 1;                 /* 1 => perspective, 0 => orthographic */

/* Draw a colored cube centered at origin sized 2x2x2 */
void draw_colored_cube(void) {
    glBegin(GL_QUADS);
    /* +Z face (front) - red */
    glColor3f(1,0,0); glVertex3f(-1.0f, -1.0f,  1.0f);
                     glVertex3f( 1.0f, -1.0f,  1.0f);
                     glVertex3f( 1.0f,  1.0f,  1.0f);
                     glVertex3f(-1.0f,  1.0f,  1.0f);
    /* -Z face (back) - green */
    glColor3f(0,1,0); glVertex3f(-1.0f, -1.0f, -1.0f);
                     glVertex3f(-1.0f,  1.0f, -1.0f);
                     glVertex3f( 1.0f,  1.0f, -1.0f);
                     glVertex3f( 1.0f, -1.0f, -1.0f);
    /* +Y face (top) - blue */
    glColor3f(0,0,1); glVertex3f(-1.0f,  1.0f, -1.0f);
                     glVertex3f(-1.0f,  1.0f,  1.0f);
                     glVertex3f( 1.0f,  1.0f,  1.0f);
                     glVertex3f( 1.0f,  1.0f, -1.0f);
    /* -Y face (bottom) - yellow */
    glColor3f(1,1,0); glVertex3f(-1.0f, -1.0f, -1.0f);
                     glVertex3f( 1.0f, -1.0f, -1.0f);
                     glVertex3f( 1.0f, -1.0f,  1.0f);
                     glVertex3f(-1.0f, -1.0f,  1.0f);
    /* +X face (right) - magenta */
    glColor3f(1,0,1); glVertex3f( 1.0f, -1.0f, -1.0f);
                     glVertex3f( 1.0f,  1.0f, -1.0f);
                     glVertex3f( 1.0f,  1.0f,  1.0f);
                     glVertex3f( 1.0f, -1.0f,  1.0f);
    /* -X face (left) - cyan */
    glColor3f(0,1,1); glVertex3f(-1.0f, -1.0f, -1.0f);
                     glVertex3f(-1.0f, -1.0f,  1.0f);
                     glVertex3f(-1.0f,  1.0f,  1.0f);
                     glVertex3f(-1.0f,  1.0f, -1.0f);
    glEnd();
}

/* Draw coordinate axes */
void draw_axes(float len) {
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    /* X - red */
    glColor3f(1,0,0); glVertex3f(0,0,0); glVertex3f(len,0,0);
    /* Y - green */
    glColor3f(0,1,0); glVertex3f(0,0,0); glVertex3f(0,len,0);
    /* Z - blue */
    glColor3f(0,0,1); glVertex3f(0,0,0); glVertex3f(0,0,len);
    glEnd();
}

/* Overlay text (small) */
void draw_text_2d(float x, float y, const char *text) {
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
      glLoadIdentity();
      gluOrtho2D(0, win_w, 0, win_h);
      glMatrixMode(GL_MODELVIEW);
      glPushMatrix();
        glLoadIdentity();
        glRasterPos2f(x, y);
        while (*text) {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *text);
            text++;
        }
      glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

/* Setup projection matrices based on mode */
void setup_projection() {
    float aspect = (float)win_w / (float)win_h;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (use_perspective) {
        /* Perspective: field-of-view, aspect, near, far
           Zoom is used to change camera distance by modifying fov slightly */
        float fov = 45.0f / zoom;   /* smaller fov => zoom-in effect */
        if (fov < 5.0f) fov = 5.0f;
        if (fov > 120.0f) fov = 120.0f;
        gluPerspective(fov, aspect, 0.1f, 100.0f);
    } else {
        /* Orthographic: left, right, bottom, top, near, far
           We use zoom to scale the ortho box */
        float size = 4.0f / zoom;   /* smaller size => zoom-in */
        float left   = -size * aspect;
        float right  =  size * aspect;
        float bottom = -size;
        float top    =  size;
        glOrtho(left, right, bottom, top, -50.0f, 50.0f);
    }
    glMatrixMode(GL_MODELVIEW);
}

/* Display callback */
void display(void) {
    glClearColor(0.95f, 0.95f, 0.95f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    setup_projection();

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (use_perspective) {
        /* Put camera back so perspective shows depth (eye, center, up) */
        gluLookAt(4.0f, 4.0f, 6.0f,   /* eye */
                  0.0f, 0.0f, 0.0f,   /* center */
                  0.0f, 1.0f, 0.0f);  /* up */
    } else {
        /* For orthographic, we prefer a somewhat further eye but no perspective */
        gluLookAt(0.0f, 0.0f, 6.0f,
                  0.0f, 0.0f, 0.0f,
                  0.0f, 1.0f, 0.0f);
    }

    /* Apply user rotation */
    glRotatef(angleX, 1.0f, 0.0f, 0.0f);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);

    /* Draw axes and a semi-transparent grid to help compare */
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    draw_axes(3.0f);

    /* Draw a reference grid on the XZ plane */
    glColor4f(0.3f, 0.3f, 0.3f, 0.25f);
    glBegin(GL_LINES);
    for (int i=-5;i<=5;i++) {
        glVertex3f(i, 0, -5); glVertex3f(i, 0, 5);
        glVertex3f(-5, 0, i); glVertex3f(5, 0, i);
    }
    glEnd();

    /* Draw cube slightly above grid */
    glPushMatrix();
      glTranslatef(0.0f, 0.8f, 0.0f);
      draw_colored_cube();
    glPopMatrix();

    /* Draw text overlay explaining current projection */
    char info[256];
    if (use_perspective)
        snprintf(info, sizeof(info), "Projection: PERSPECTIVE  (press 'o' for ORTHOGRAPHIC)  | zoom: %.2f", zoom);
    else
        snprintf(info, sizeof(info), "Projection: ORTHOGRAPHIC (press 'p' for PERSPECTIVE)  | zoom: %.2f", zoom);
    draw_text_2d(10, win_h - 20, info);

    draw_text_2d(10, 10, "Controls: Arrow rotate  |  + - zoom  |  p (perspective)  o (ortho)  r reset  Esc exit");

    glutSwapBuffers();
}

/* Reshape callback */
void reshape(int w, int h) {
    if (h == 0) h = 1;
    win_w = w; win_h = h;
    glViewport(0, 0, w, h);
}

/* Keyboard input */
void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
        case 27: exit(0); break; /* Esc */
        case 'p': use_perspective = 1; break;
        case 'o': use_perspective = 0; break;
        case '+': zoom *= 1.12f; if (zoom > 10.0f) zoom = 10.0f; break;
        case '-': zoom /= 1.12f; if (zoom < 0.1f) zoom = 0.1f; break;
        case 'r': angleX = 20.0f; angleY = -30.0f; zoom = 1.0f; use_perspective = 1; break;
        default: break;
    }
    glutPostRedisplay();
}

/* Special keys (arrow keys) */
void special_keys(int key, int x, int y) {
    (void)x; (void)y;
    const float rot_step = 5.0f;
    switch (key) {
        case GLUT_KEY_LEFT:  angleY -= rot_step; break;
        case GLUT_KEY_RIGHT: angleY += rot_step; break;
        case GLUT_KEY_UP:    angleX -= rot_step; break;
        case GLUT_KEY_DOWN:  angleX += rot_step; break;
        default: break;
    }
    glutPostRedisplay();
}

/* Simple instructions at start */
void print_console_help() {
    printf("Projection demo (Orthographic vs Perspective)\n");
    printf("Controls:\n");
    printf("  p - perspective\n");
    printf("  o - orthographic\n");
    printf("  Arrow keys - rotate\n");
    printf("  + / - - zoom in/out\n");
    printf("  r - reset\n");
    printf("  Esc - exit\n");
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(win_w, win_h);
    glutCreateWindow("Projection: Orthographic vs Perspective - Demo (C / OpenGL)");

    /* Basic GL state */
    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special_keys);

    print_console_help();
    glutMainLoop();
    return 0;
}
