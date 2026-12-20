#include "glwidgetx.h"
#include <iostream>
GLWidgetX::GLWidgetX(QWidget *parent) : QGLWidget (parent)
{
}


void GLWidgetX::resizeGL( int w, int h )
{
glViewport(0, 0, (GLsizei) w, (GLsizei) h);
}

void GLWidgetX::paintGL()
{
    glClear (GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    std::cout << "painting...\n";
}

QSize GLWidgetX::minimumSizeHint () const
{
    return QSize (200,100);
}

QSize GLWidgetX::sizeHint () const
{
    return QSize (800,600);
}

void GLWidgetX::keyPressEvent( QKeyEvent* e )
{

}
