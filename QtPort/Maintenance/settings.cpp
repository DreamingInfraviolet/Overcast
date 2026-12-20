#include "settings.h"


namespace Variables
{

using namespace std;
using namespace FileSystem;


Settings::Settings()
{
    parser = nullptr;
}

Settings::Settings (IniParser* parser_, const string& activeSystem_)
{
    parser = nullptr;
    attachParser (parser_, activeSystem_);
}



bool Settings::convert (int& out, const string& in)
{
    out = atoi (in.c_str());
    return true;
}
bool Settings::convert (unsigned& out, const string& in)
{
    out = (unsigned)strtoul (in.c_str(), NULL, 0);
    return true;
}
bool Settings::convert (long& out, const string& in)
{
    out = atol (in.c_str());
    return true;
}
bool Settings::convert (long long& out, const string& in)
{
    out = atoll (in.c_str());
    return true;
}
bool Settings::convert (unsigned long long& out, const string& in)
{
    out = strtoull (in.c_str(), NULL, 0);
    return true;
}
bool Settings::convert (float& out, const string& in)
{
    out = strtof (in.c_str(), NULL);
    return true;
}
bool Settings::convert (double& out, const string& in)
{
    out = strtod (in.c_str(), NULL);
    return true;
}
bool Settings::convert(bool& out, string in)
{
    for (unsigned i = 0; i < in.size(); ++i)
        in[i] = tolower (in[i]);

    if (in == "true" || in == "1")
    {
        out = true;
        return true;
    }
    else if (in == "false" || in == "0")
    {
        out = false;
        return true;
    }
    //If not a proper boolean value
    return false;
}


bool Settings::attachParser (IniParser* parser_, const string& activeSystem_)
{
    if (parser_ == nullptr || !parser_->initialised())
    {
        cout << "Could not prepare Settings: Ini parser not initialised!\n";
        return false;
    }

    SystemList::const_iterator newSystemLoc = parser_->find(activeSystem_);
    if (newSystemLoc == parser_->end())
    {
        cout << "Warning: Could not find system " << activeSystem_ << " in ini parser!\n";
    }


    parser = parser_;
    activeSystem = activeSystem_;
    systemLoc = newSystemLoc;
    return true;
}


template <class T>
T Settings::initialiseVar (const string& name, T defaultValue)
{
    T output;

    if (parser == nullptr || !parser->initialised())
    {
        cout <<"Attempting to use an uninitialised parser to initialise a varaible! Returning default.\n";
        return defaultValue;
    }


    //Look for the command name in the parser.
    map<string,string>::const_iterator commandLoc = systemLoc->second.find (name);
    if (commandLoc == systemLoc->second.end())
    {
        //If command not found, set default.
        return defaultValue;
    }

    //If the command is found, parse it appropriately:


    if (!convert (output, commandLoc->second))
    {
        cout << "Warning: Could not parse ini value " << commandLoc->second << " for element " << commandLoc->first <<".\n";
        return defaultValue;
    }
    else
        return output;
}


}
