#include "qglcontextadapter.h"

#if defined (Q_WS_X11)
#include <QX11Info>
#include <GL/glx.h>
#include <GL/glxext.h>
void SetyupQGLFormatFromVisual (Display* display, XVisualInfo* visual, QGLFormat& format);
#endif

QGLContextAdapter::QGLContextAdapter(const Config& config):QGLContext(QGLFormat())
    {
    gl_context.reset(createGLContext());
    GLContext::WMInformation wmInfo;
    GLContext::ContextPreconfigurationOut contextPreconf;

#if defined (Q_WS_X11)
    XVisualInfo* visual;
    wmInfo.display=QX11Info::display();
    wmInfo.screen_idx=0;
    contextPreconf.visual=&visual;
#endif

    gl_context->configure(config,wmInfo,contextPreconf);
    QGLFormat newFormat;

#if defined (Q_WS_X11)
    SetupQGLFormatFromVisual (QX11Info::display(), visual, newFormat);
#else
    SetupQGLFormatFromConfig (config, newFormat);
#endif

    setFormat (newFormat);
    }



    QGLContextAdapter::~QGLContextAdapter()
    {
        setValid(false);
    }

    bool QGLContextAdapter::chooseContext (const QGLContext* shared=0)
    {
        QPaintDevice * dev = device();
         QGLWidget * widget = dynamic_cast<QGLWidget *>(dev);

         GLContext::WindowInformation winInfo;

        #if defined(Q_WS_X11)
         Window window = widget->winId();
         win_info.window_handle = &( window );
        #elif defined(Q_WS_WIN)
         HWND window_handle = widget->winId();
         win_info.window_handle = &window_handle;
        #endif

         vglc::GLContext * shared_ctx = NULL;

         if( shared != NULL )
         {
          QGLContextAdapter const * context_adapter = dynamic_cast<QGLContextAdapter const *>(shared);
          if( context_adapter != NULL )
          {
           shared_ctx = context_adapter->gl_context.get();
          }
         }

         gl_context->create( winInfo, shared_ctx );

         setWindowCreated( true );

         return true;
    }

    void QGLContextAdapter::makeCurrent()
    {
        gl_context->bind();
    }

    void QGLContextAdapter::doneCurrent()
    {
        gl_context->unbind();
    }

    void QGLContextAdapter::swapBuffers() const
    {
        gl_context->swap();
    }



    void QGLContextAdapter::SetupQGLFormatFromConfig (const GLContext::Config& config, QGLFormat& format)
    {
        format.setAccum(false);
        format.setAccumBufferSize(0);
        format.setAlpha(config.alpha_size>0);
        format.setAlphaBufferSize(config.alpha_size);
        format.setGreenBufferSize(config.green_size);
        format.setBlueBufferSize(config.blue_size);
        format.setRedBufferSize(config.red_size);
        format.setRgba(true);
        format.setDepth(config.depth_size>0);
        format.setDepthBufferSize(config.depth_size);
        format.setDirectRendering(true);
        format.setDoubleBuffer(config.double_buffer);
        format.setSampleBuffers (config.sample_count>1);
        format.setSamples(config.sample_count);
        format.setStencil(config.stencil_size>0);
        format.setStencilBufferSize(config.stencil_size);
        format.setStereo(config.stereo);
        format.setOverlay(false);
        format.setPlane(0);
        format.setProfile(QGLFormat::CoreProfile);
        format.setSwapInterval(0);
        format.setVersion(3,1);
    }


    #if defined(Q_WS_X11)
struct GetVisualAttrib
{
    GetVisualAttrib(Display* display,XVisualInfo* visual):display(display), visual(visual)
    {
    }

    int operator() (int attrib)
    {
        int value;
        glxGetConfig(display,visual,attrib,&value);
        return value;
    }

    Display* dispaly;
    XVisualInfo* visual;
};

void SetupQGLFormatFromVisual (Display* display, XVisualInfo* visual, QGLFormat& format)
{
    GetVisualAttrib getter(display,visual);
    const int accum_red_size = getter(GLX_ACCUM_RED_SIZE);
    const int accum_green_size = getter(GLX_ACCUM_GREEN_SIZE);
    const int accum_blue_size = getter(GLX_ACCUM_BLUE_SIZE);
    const int accum_alpha_size = getter(GLX_ACCUM_ALPHA_SIZE);
    const int accum_size = getter(accum_red_size+accum_green_size+accum_blue_size+accum_alpha_size);

    int const depth_size = getter( GLX_DEPTH_SIZE );
     format.setDepth( depth_size > 0 );
     format.setDepthBufferSize( depth_size );

     format.setDirectRendering( true );

     format.setDoubleBuffer( getter(GLX_DOUBLEBUFFER) );

     format.setSampleBuffers( false );
     format.setSamples(0);

     const int stencil_size = getter(GLX_STENCIL_SIZE);
     format.setStencil( stencil_size > 0 );
     format.setStencilBufferSize( stencil_size );

     format.setStereo( getter(GLX_STEREO) );

     format.setOverlay( false );
     format.setPlane( 0 );
     format.setProfile( QGLFormat::CoreProfile );
     format.setSwapInterval( 0 );
     format.setVersion( 3, 1 );
}
#endif

