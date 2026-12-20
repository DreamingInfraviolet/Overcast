#pragma once

#include <GL/glew.h>
#include "glm/gtc/matrix_transform.hpp"
#include <vector>
#include "Actor/camera.h"
#include "Actor/light.h"
#include "typedefs.h"

;

class Object3DInstance;


//A container to store information relevant to all instances :3
class Object3D
{
private:

	bool loaded;

	GLuint vertexBuffer;
	GLuint UVBuffer;
	GLuint normalBuffer;
	GLuint elementBuffer;

	std::string path;

	GLuint vertexSize;
	GLuint UVSize;
	GLuint normalSize;
	GLuint indexSize;

	bool isInGPU;
	bool isInCPU;

	std::vector <Object3DInstance*> instances;

	std::vector <GLfloat> vertices;
	std::vector <GLfloat> collisionVertices;
	std::vector <GLfloat> UVCoords;
	std::vector <GLfloat> normals;
	std::vector <ElementIndexType> indices;


public:
	enum LoadLocation {CPU = 2, GPU = 4};

	Object3D ();

	bool load (std::string fileLocationOld, int loadLocationEnum);

	bool inGPU ();
	bool inCPU ();

	std::string getPath ();

	GLuint getVertexSize  ();
	GLuint getUVSize	  ();
	GLuint getNormalSize  ();
	GLuint getIndexSize   ();

	Object3DInstance* createInstance ();

	void pushBackInstance (Object3DInstance* newInstance); //Copies the pointer of an instance. The parent should be informed.
    void popBackInstance ();
	void clear ();

	void detachInstance (unsigned position);
	void deleteInstance (unsigned position);

	void deleteAllInstances ();

	unsigned instanceCount ();

	void drawAll (Camera* camera);
};



//should not be added manually :) If the other class tries to delete, a nuclear explosion happens.
class Object3DInstance
{
private:
	GLuint MVPID;
	GLuint MID;
	GLuint VID;
	GLuint lightPosID;
	GLuint lightIntensityID;
	GLuint lightColourID;
	GLuint cameraPosID;

	glm::vec3 position;
	glm::vec3 rotation;
	glm::vec3 scale;

	glm::mat4 matrix;

	glm::mat4 MVP;

	glm::mat4 scaleMat;
	glm::mat4 positionMat;
	glm::mat4 rotationMat;

	GLuint textureUniLoc;
	GLuint textureID;

	GLuint shader; //To be replaced with material!

	Object3D* parent;

	bool isValid;
	bool matrixConstructed;

	void initialise ();

public:

	unsigned int collisionMask;

	Object3DInstance ();
	Object3DInstance (Object3D* parent_);


	void draw (Camera* camera);

	void setPosition (float x, float y, float z);
	void setRotation (float x, float y, float z);
	void setScale    (float x, float y, float z);

	glm::vec3 getPosition ();
	glm::vec3 getRotation ();
	glm::vec3 getScale    ();


	bool setShader (GLuint shaderID);
	bool setTexture (GLuint newTextureID); //To be replaced with material!
	void setParent (Object3D* parent_);

	void getShader (GLuint shaderID);
	void getTexture (GLuint newTextureID); //To be replaced with material!s
	Object3D* getParent ();

	void computeModelMatrix ();

	bool valid ();
	void invalidate ();
	bool isMatrixConstructed ();

	Light tempLight;
};

