#ifndef GLCONTEXTADAPTER_H
#define GLCONTEXTADAPTER_H
#include "glcontext.h"
#include <QGLContext>
#include <memory>

//Credit for custom GL Context:
//http://virtrev.blogspot.fr/2012/12/custom-opengl-context-with-qt.html

//Must be allocated on the heap
class QGLContextAdapter:public QGLContext
{
public:
    explicit QGLContextAdapter(const Config& config);
    ~QGLContextAdapter();

    bool chooseContext (const QGLContext* shareContext=0) override;
    void makeCurrent() override;
    void doneCurrent() override;
    void swapBuffers() const override;

    void setDevice (QPaintDevice* device) {QGLContext::setDevice(device);)}

private:
    void SetupQGLFormatFromConfig (const GLContext::Config& config, QGLFormat& format);
    std::unique_ptr<GLContext> gl_context;



};

#endif // GLCONTEXTADAPTER_H
