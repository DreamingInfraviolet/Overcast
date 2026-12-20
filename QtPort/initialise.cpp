
#include "Maintenance/iniparser.h"
#include "Settings/EngineSettings.h"
#include "Settings/GameSettings.h"



//Declare global settings containers:
extern EngineSettings engineSett;
extern GameSettings gameSett;

bool InitialiseVariables ()
{
    FileSystem::IniParser engineParser;
    FileSystem::IniParser gameParser;
    engineParser.parseFile("Engine/engineconfig.ini");
    gameParser.parseFile ("Game/config.ini");

    engineSett.attachParser (&engineParser, "ENGINE");
    gameSett.attachParser (&gameParser, "GAME");

    engineSett.init();
    gameSett.init();
    return true;
}
