#ifndef GAMESETTINGS_H
#define GAMESETTINGS_H

#include "Maintenance/settings.h"
class GameSettings:public Variables::Settings
{
public:
    GameSettings ();
    void init ();
    double cameraMaxLookUp;
    double cameraMaxLookDown;
};


#endif // GAMESETTINGS_H
