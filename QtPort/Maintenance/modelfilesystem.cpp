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



    bool isModel (string& name, bool vmf)
    {
        vector<string> supportedFormats;

        if (!vmf)
        {
            supportedFormats.push_back ("obj");
            supportedFormats.push_back ("3ds");
        }
        else
        {
            supportedFormats.push_back (CUSTOM_OBJECT_FORMAT);
        }

        if (!is_regular_file (name)) return false;

        //Check if it's one of the supported formats

        unsigned extensionPos = name.rfind (".");
        if (extensionPos == (unsigned)string::npos) return false; //If no extension.

        string extension = name.substr (extensionPos + 1);


        bool supported = false;
        for (unsigned i = 0; i < supportedFormats.size(); i++)
        {
            if (extension == supportedFormats[i])
            {
                supported = true;
                break;
            }
        }

        return supported;
    }


    void toSpecialPath (string* path)
    {
        path->replace (path->find ("models"), sizeof ("models")-1, "PROCESSED_MODELS/models");

        unsigned extensionPos (path->rfind('.'));
        if (extensionPos == (unsigned)string::npos) return; //If not a model

        path->erase (path->begin()+extensionPos, path->end());
        path->append (CUSTOM_OBJECT_FORMAT);
    }

    bool processModel (const char fileLocation [])
    {
        std::cout << "Processing model \"" << fileLocation << "\"\n";
        ifstream modelFile (fileLocation);

        if (!modelFile)
        {
            std::cout << "Could not open \"" << fileLocation << "\"! :/\n";
            return false;
        }

        //Under construction:
        Assimp::Importer importer;

        importer.SetPropertyInteger ("AI_CONFIG_PP_RVC_FLAGS", aiComponent_COLORS |
            aiComponent_BONEWEIGHTS |
            aiComponent_ANIMATIONS |
            aiComponent_TEXTURES |
            aiComponent_LIGHTS |
            aiComponent_CAMERAS |
            aiComponent_MATERIALS |
            aiComponent_TANGENTS_AND_BITANGENTS);

        const aiScene* scene = importer.ReadFile (fileLocation,
            aiProcess_Triangulate |
            aiProcess_JoinIdenticalVertices |
            aiProcess_RemoveComponent |
            aiProcess_GenNormals |
            aiProcess_ImproveCacheLocality |
            aiProcess_FixInfacingNormals |
            aiProcess_FindDegenerates |
            aiProcess_SortByPType |
            aiProcess_FindInvalidData |
            aiProcess_GenUVCoords |
            aiProcess_FlipUVs);

        if (!scene)
        {
            std::cout << "Could not load " << "fileLocation! Error: " << importer.GetErrorString() << "\n";
            return false;
        }

        vector <float> vertices;
        vector <float> vertices_collision;
        vector <float> UVCoords;
        vector <float> normals;
        vector <ElementIndexType> indices;

        vertices.reserve (scene->mNumMeshes);
        //UVCoords.reserve (scene->


        for (unsigned m = 0; m < scene->mNumMeshes; m++) //For every model
        {
            aiMesh* mesh = scene->mMeshes[m]; //Get the mest of the model

//			if (string(mesh->mName.C_Str()).find(COLLISION_KEYWORD) != string::npos) //If collision mesh, process faces... Needs work

            //else    //If normal mesh
            {
                const aiVector3D Zero3D(0.0f, 0.0f, 0.0f);

                for (unsigned p = 0; p < mesh->mNumVertices; p++) //Fill the usual vectors
                {
                    const aiVector3D* pPos		= &(mesh->mVertices[p]);
                    const aiVector3D* pNormal   = &(mesh->mNormals[p]);
                    const aiVector3D* pTexCoord = (mesh->HasTextureCoords(0)) ? &(mesh->mTextureCoords[0][p]) : &Zero3D;

                    vertices.push_back (pPos->x);
                    vertices.push_back (pPos->y);
                    vertices.push_back (pPos->z);

                    normals.push_back (pNormal->x);
                    normals.push_back (pNormal->y);
                    normals.push_back (pNormal->z);

                    UVCoords.push_back (pTexCoord->x);
                    UVCoords.push_back (pTexCoord->y);
                }



                for (unsigned f = 0; f < mesh->mNumFaces; f++) //For every face, get the indices:
                {
                    const aiFace& face = mesh ->mFaces [f]; //Get face

                    for (unsigned v = 0; v < face.mNumIndices; v++) //For every vertex in the face:
                    {
                    indices.push_back (face.mIndices[v]);
                    }
                }
            }

        }



        //



        string newPath = fileLocation;
        toSpecialPath (&newPath);

        string newDir = newPath;
        newDir.erase (newDir.begin()+((newPath.find("\\") == string::npos) ? newPath.rfind("/"):newPath.rfind("\\")), newDir.end());

        boost::filesystem::create_directories (newDir);

        ofstream OutputFile (newPath, ios::binary | ios::trunc);

        if (!OutputFile)
        {
            cout << "Could not create location: " << newDir << "\n";
            return false;
        }
        unsigned int vertSize			  = vertices.size();
        unsigned int vert_collisionSize   = vertices_collision.size();
        unsigned int UVSize				  = UVCoords.size();
        unsigned int normalSize			  = normals.size();
        unsigned int indicesSize		  = indices.size();

        OutputFile.seekp (0);
        OutputFile.write (reinterpret_cast<char*>(&vertSize),			sizeof(unsigned));
        OutputFile.write (reinterpret_cast<char*>(&vert_collisionSize), sizeof(unsigned));
        OutputFile.write (reinterpret_cast<char*>(&UVSize),			    sizeof(unsigned));
        OutputFile.write (reinterpret_cast<char*>(&normalSize),			sizeof(unsigned));
        OutputFile.write (reinterpret_cast<char*>(&indicesSize),		sizeof(unsigned));

        if (vertices.size()!=0)
        OutputFile.write (reinterpret_cast<char*>(&vertices[0]),			vertices.size()*sizeof(float));
        if (UVCoords.size()!=0)
        OutputFile.write (reinterpret_cast<char*>(&UVCoords[0]),		    UVCoords.size()*sizeof(float));
        if (normals.size()!=0)
        OutputFile.write (reinterpret_cast<char*>(&normals[0]) ,			normals.size() *sizeof(float));
        if (vertices_collision.size()!=0)
        OutputFile.write (reinterpret_cast<char*>(&vertices_collision[0]) , vertices_collision.size()*sizeof(float));
        if (indices.size()!=0)
        OutputFile.write (reinterpret_cast<char*>(&indices[0]) ,			indices.size() *sizeof(ElementIndexType));

        OutputFile.close();

        return true;

    }



    bool generateIndex (fstream& index,  map<string, pair<unsigned, unsigned> >& OldNormalObjectIndex, map<string, pair<unsigned, unsigned> >& NormalObjectList, const char location [])
    {
        index.close();
        index.open (location, ios::trunc | ios::out | ios::in);
        if (!index)	return false;

        //Traverse normal object list:
        for (map<string,pair<unsigned,unsigned> >::const_iterator it = NormalObjectList.begin();
            it != NormalObjectList.end(); ++it)
        {
            if (OldNormalObjectIndex.find(it->first) == OldNormalObjectIndex.end() && processModel (it->first.c_str()))
                index << it->first <<'\n' << it->second.first << '\n' << it->second.second << '\n';

        }

        return true;

    }

    void CommenceModelFileSystem ()
    {

        char StructureIndexPath[] = "Game/PROCESSED_MODELS/StructureIndex.index";
        char ModelPath         [] = "Game/models/";


        cout << "Checking model filesystem consistency...\n";

        //Open/Recreate StructureIndex
        fstream StructureIndex (StructureIndexPath, ios::in | ios::out);
        if (!StructureIndex)
        {
            cout << "Index not found. Creating...\n";
            StructureIndex.close();

            //Create:
            StructureIndex.open (StructureIndexPath, ios::out);
            StructureIndex.close();
            StructureIndex.open (StructureIndexPath, ios::in | ios::out);
            //

            if (!StructureIndex)
            {
                cout << "FATAL ERROR: Could not create StructureIndex.index\n";
                return;
            }
        }

        ///////////////////////////////


        //Get list of models in /object
        recursive_directory_iterator rdi (ModelPath);
        recursive_directory_iterator end_rdi;

        map<string, pair<unsigned,unsigned>> NormalObjectList;
        for (; rdi != end_rdi; rdi++)
        {
            string path = (*rdi).path().string();
            if (!isModel (path)) continue;

            unsigned  size = (unsigned)file_size (path);
            unsigned lastWriteTime = (unsigned)last_write_time (path);



            NormalObjectList[path] = pair<unsigned,unsigned> (size, lastWriteTime);
        }
        //


        //Read in list of models in /object from INDEX
        map<string, pair<unsigned,unsigned>> NormalObjectIndex;
        {
            string line;
            while (getline (StructureIndex, line))
            {
                if (line.size()==0) continue;
                string size, lastWriteTime;
                getline (StructureIndex,size);
                getline (StructureIndex, lastWriteTime);

                NormalObjectIndex[line] = pair<unsigned,unsigned> (stoul (size),stoul(lastWriteTime));
            }

        }
        map<string, pair<unsigned,unsigned>> OldNormalObjectIndex;

        if (NormalObjectIndex.empty ()) generateIndex (StructureIndex, OldNormalObjectIndex, NormalObjectIndex, StructureIndexPath);
        //



        bool modified = false;

        //Iterate through NormalObjectList and check whether it is indexed and the index matches
        for (map<string, pair<unsigned, unsigned> >::const_iterator it = NormalObjectList.begin();
            it != NormalObjectList.end();
            ++it)
        {
            //Check if indexed file's special version exists and is up to date. If not:
            map<string, pair<unsigned, unsigned> >::const_iterator it2 = NormalObjectIndex.find (it->first);
            if (it2 == NormalObjectIndex.end() || it->second.first != it2->second.first || it->second.second != it2->second.second)
            {
                //If not, add to index:
                //processModel (it->first.c_str());
                NormalObjectIndex[it->first] = pair<unsigned,unsigned> (it->second.first, it->second.second);

                modified = true;
            }

        }



        //Iterate through NormalObjectIndex and check whether it still exists. If not, delete the copy.
        for (map<string, pair<unsigned, unsigned> >::const_iterator it = NormalObjectIndex.begin();
            it != NormalObjectIndex.end();
            ++it)
        {
            //Check if indexed file's normal version exists:
            map<string, pair<unsigned, unsigned> >::const_iterator it2 = NormalObjectList.find (it->first);
            if (it2 == NormalObjectList.end())
            {
                //If original does not exist, delete special version (it):
                string path = it->first;
                toSpecialPath (&path);

                if (exists (path))
                {
                    remove (path);
                }

                //Remove directory if it is empty


                if (path.rfind ("\\") == string::npos)
                    path.erase (path.begin() + path.rfind ('/'), path.end());
                else
                    path.erase (path.begin() + path.rfind ('\\'), path.end());
                path += "/";

                recursive_directory_iterator rdi (path);
                recursive_directory_iterator end_rdi;

                bool isEmpty = true;
                for (; rdi != end_rdi; rdi++)
                {
                    string subPath = (*rdi).path().string();


                    if (isModel (subPath, true))
                    {
                        isEmpty = false;
                        break;
                    }
                }

                if (isEmpty) remove (path); //Last edited around here
                //

                modified = true;
            }
        }


        if (modified)
        {
            //Recreate index file using index map:
            StructureIndex.close();
            StructureIndex.open (StructureIndexPath, ios::out | ios::trunc |ios::in);
            if (!generateIndex (StructureIndex, OldNormalObjectIndex, NormalObjectIndex, StructureIndexPath))
            {
                cout << "FATAL ERROR: Could not update index.\n";
                return;
            }
        }

    }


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
