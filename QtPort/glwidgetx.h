#ifndef GLWIDGETX_H
#define GLWIDGETX_H



#include <QGLWidget>
#include <QSize>
#include "glcontext.h"
#include "qglcontextadapter.h"

GLContext::Config config;

QGLContextAdapter* create_context()
{
    return new QGLContextAdapter(config);
}

GLWindget::GLWindget(QWidget* parent):
class GLWidgetX : public QGLWidget
{
    Q_OBJECT
public:

    GLWidgetX(QWidget *parent = 0);




    //void initializeGL();
    //void resizeGL( int w, int h );
    //void paintGL();

    //QSize minimumSizeHint () const;
    //QSize sizeHint () const;

    //void keyPressEvent( QKeyEvent* e );

signals:

public slots:

};







#endif // GLWIDGETX_H










