#ifndef MODELFILESYSTEM_H
#define MODELFILESYSTEM_H

class ModelFileSystem
{
public:
    ModelFileSystem();
};




#include <fstream>
#include <iostream>
#include <vector>
#include <boost/filesystem/operations.hpp>
#include <map>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>     // Post processing flags

#define BOOST_FILESYSTEM_NO_DEPRECATED
#include "Maintenance/modelfilesystem.h"
#include "typedefs.h"


using namespace std;
using namespace boost::filesystem;

namespace FileSystem
{
#define CUSTOM_OBJECT_FORMAT ".vmf"
#define COLLISION_KEYWORD "_COLLIDE"



    bool isModel (string& name, bool vmf = false);

    void toSpecialPath (string* path);
    bool processModel (const char fileLocation []);

    bool generateIndex (fstream& index,  map<string, pair<unsigned, unsigned> >& OldNormalObjectIndex, map<string, pair<unsigned, unsigned> >& NormalObjectList, const char location []);
    void CommenceModelFileSystem ();

}


/*
Plan:
Scan through the index. The first thing the index contains is the list of files
and their sizes in the normal object folder. If a mismatch occurs, a change occured:
.Check if an item was removed. If so, remove the appropriate special copy
.Otherwise, item was created. Process and create new copy.

if the mismatch was in size, OR DATE MODIFIED, reprocess.

/////////////////////////////////
Index file structure:
Normal path
Normal size
Normal date modified
#
Special path
/////////////////////////////////

/////////////////////////////////
New binary object file structure:
Vert count		      - uint
Vet collision count   - uint
UV count		      - uint
Normal count	      - uint
Indices count		  - uint
Vert values		      - float
Vert collision values - float
UV values		      - float
Normal values	   	  - float
Indices				  - sizeof (ElementIndexType);
/////////////////////////////////

/////////////////////////////////
Load special object:
Reserve vert and uv
Traverse vert and grab data into vector
Traverse UV and grab data into vector
Generate normals
/////////////////////////////////

/////////////////////////////////
Save special object:
Just read .obj using old method.
Save vert count
Save UV count
Write all vertex values
Write all UV values
/////////////////////////////////
*/


#endif // MODELFILESYSTEM_H
