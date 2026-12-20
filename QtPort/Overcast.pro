#-------------------------------------------------
#
# Project created by QtCreator 2014-04-11T19:57:17
#
#-------------------------------------------------

CONFIG -= qt

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

QMAKE_LFLAGS += -v
TARGET = Overcast
TEMPLATE = app

DEFINES+=__WXGTK__

CONFIG += console

QMAKE_CXXFLAGS += -std=c++11


LIBS += -L$$PWD/ThirdParty/Assimp/ -lassimp \
        -L$$PWD/ThirdParty/GLEW/   -lGLEW \
        -L$$PWD/ThirdPart/Boost/   -lboost_filesystem \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_adv-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_aui-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_gl-3.0 \
       # -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_propgrid-3.0 \
       # -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_qa-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_ribbon-3.0 \
      # -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_stc-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_xrc-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_baseu-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_baseu-3.0 \
      #  -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_baseu_net-3.0 \
     #   -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_baseu_xml-3.0 \
       # -L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwxscintilla-3.0 \
#-L$$PWD/Overcast/ThirdParty/wxWidgets-3.0.0/gtk-build/lib/ -lwx_gtk2u_core-3.0 \
                -lglut \
                -lGL


debug: LIBS += -L$$PWD/ThirdPart/Boost/debug/ -lboost_system
release: LIBS+= -L$$PWD/ThirdPart/Boost/release/ -lboost_system

SOURCES += main.cpp#\
  #  render.cpp \
  #  objectlist.cpp \
  #  initialise.cpp \
  #  Settings/EngineSettings.cpp \
  #  Settings/GameSettings.cpp \
   # Actor/camera.cpp \
   # Actor/light.cpp \
  #  Actor/shader.cpp \
  #  Actor/texturedds.cpp \
  #  Actor/object3D.cpp \
  #  Maintenance/errorhandling.cpp \
  #  Maintenance/iniparser.cpp \
  #  Maintenance/mathdrak.cpp \
  #  Maintenance/modelfilesystem.cpp \
   # Maintenance/settings.cpp

#HEADERS  += \
 #   typedefs.h \
 #   Settings/EngineSettings.h \
 #   Settings/GameSettings.h \
 #   Actor/camera.h \
#   Actor/light.h \
#    Actor/shader.h \
 #   Actor/texturedds.h \
 #   Actor/object3D.h \
 #   Maintenance/errorhandling.h \
  #  Maintenance/iniparser.h \
  #  Maintenance/mathdrak.h \
  #  Maintenance/modelfilesystem.h \
   # Maintenance/settings.h \
  #  initialise.h




INCLUDEPATH += $$PWD/ThirdParty/Assimp/include
DEPENDPATH += $$PWD/ThirdParty/Assimp/include
