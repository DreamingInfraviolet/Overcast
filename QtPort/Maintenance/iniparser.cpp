#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <map>

#include <Maintenance/iniparser.h>






namespace FileSystem
{

inline bool IniParser::isblank(char c)
{
    return (isalnum (c) || c == '_' || c == '#' || c == '[' || c == ']' || c == '$') ? false:true;
}


void IniParser::toLowerCase(string & text)
{
    for (unsigned i = 0; i < text.length(); i++)
    {
        text[i] = tolower(text[i]);
    }
}


void IniParser::toUpperCase(string & text)
{
    for (unsigned i = 0; i < text.length(); i++)
    {
        text[i] = toupper(text[i]);
    }
}


void IniParser::removeSpacesFromSides (string& str)
{
    unsigned startPos = 0;
    unsigned endPos = 0;
    for (unsigned j = 0; j < str.size(); ++j)
    {
        if (!isblank(str[j]))
        {
            startPos = j;
            break;
        }
    }

    for (unsigned j = str.size() - 1; j > startPos; --j)
    {
        if (!isblank(str[j]))
        {
            endPos = j+1;
            break;
        }
    }

    if (endPos == 0 && !isblank (str[0])) //If useful string is only of length 1
        ++endPos;


    str = str.substr(startPos, endPos - startPos);
}


bool IniParser::parseFile (const char path[])
{

    fstream file(path, ios::in);

    if (!file)
    {
        cerr << "Error opening " << path << '\n';
        return false;
    }

    systems.clear();

    string activeSystem = "DEFAULT";

    string temp;

    unsigned lineNo = 0;
    unsigned ustrnpos = (unsigned)string::npos; //For some reason, it can return it in long format. Weird!

    while (getline(file, temp))
    {
        ++lineNo;

        //Discard invalid lines :3

        if (temp.size()==0) continue;

        unsigned eqPos = temp.find('=');


        if (eqPos == ustrnpos)
        {
            //Possibly a comment? Check...
            removeSpacesFromSides (temp);

            if (temp.size()==0) continue; //Just empty line

            //If a command to change the system:
            if (temp[0] == '[')
            {
                unsigned endPos = temp.rfind(']');

                if (endPos==ustrnpos) //If no ending symbol (invalid. Could guess, but best ignored)
                {
                    cout << "Invalid line " << lineNo << " in "  << path << " System declaration missing ']'.\n";
                    continue;
                }


                activeSystem = temp.substr (1,endPos-1);
                toUpperCase (activeSystem);
                removeSpacesFromSides (activeSystem);

                continue;
            }

            if (temp[0]!='#') //Not a comment. Weird.
                cout << "Invalid line " << lineNo << " in " << path << " : Non-comment line does not contain '='.\n";

            continue; //No need to proccess further either way
        }

        toLowerCase(temp);

        // split (into arr[0] and arr[1])
        string arr [2];
        arr[0] = temp.substr(0, eqPos);
        arr[1] = temp.substr(eqPos + 1);

        removeSpacesFromSides (arr[0]);
        removeSpacesFromSides (arr[1]);

        //If either side is empty:
        if (arr[0].size()==0 || arr[1].size() == 0)
        {
            cout << "Invalid line " << lineNo << " in "  << path << " : One or more sides of an association are empty.\n";
            continue;
        }

        //If still a comment:
        if ((arr[0])[0] == '#')
            continue;


        //If commands contain spaces:
        if ((unsigned)arr[0].find(' ') != ustrnpos || (unsigned)arr[1].find(' ') != ustrnpos
                || (unsigned)arr[0].find('\t') != ustrnpos || (unsigned)arr[1].find('\t') != ustrnpos)
        {
            cout << "Invalid line " << lineNo << " in "  << path << " : Name of command contains spaces.\n";
            continue;
        }





        //map<system, map<a,b> >

        //If system does not exist:
        SystemList::iterator sPos = systems.find(activeSystem);
        if (sPos == systems.end())
        {
            map<string, string> entry;
            entry[arr[0]] = arr[1];
            systems[activeSystem] = entry;
        }

        //If system exists, update the internal map:
        else
        {
            sPos->second[arr[0]] = arr[1];
        }

    }



    init = true;
    return true;

}


void IniParser::clear()
{
    systems.clear();
    init = false;
}

bool IniParser::initialised ()
{
    return init;
}


SystemList::const_iterator IniParser::find (const string& system)
{
    return systems.find (system);
}

SystemList::const_iterator IniParser::begin ()
{
    return systems.begin();
}
SystemList::const_iterator IniParser::end ()
{
    return systems.end();
}

}//End of namespace
