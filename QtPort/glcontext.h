#ifndef GLCONTEXT_H
#define GLCONTEXT_H

class GLContext
{
    struct Config; //Portable info
    struct WMInformation; //Platform specific info
    struct ContextPreconfigurationOut; // Platform specific info to adapt QGLWindget
    struct WindowInformation; //Playform specific qglwidget windows information

    virtual ~GLContext();

    virtual void configure (const Config& config,
                            const WMInformation& wmInformation,
                            ContextPreconfigurationOut& contextPreconfigurationOut) =0;
    virtual void create (const WindowInformation& windowInformation, GLCotext* shared) =0;
    virtual void bind () = 0;
    virtual void unbind = 0;
    virtual void swap () = 0;

    GLContext* createGLContext();
}


#endif // GLCONTEXT_H
