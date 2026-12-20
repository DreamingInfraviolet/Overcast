
#include <iostream>
#include <string>
#include <fstream>
#include <GL/glew.h>
#include "Maintenance/errorhandling.h"
#include "Actor/camera.h"

#include "object3D.h"

#include "light.h"
#include "Maintenance/modelfilesystem.h"
#include "typedefs.h"

#include "glm/gtc/matrix_transform.hpp"

extern glm::mat4 projectionMatrix;

	Object3D::Object3D ()
	{
		loaded = false;

		isInGPU = false;
		isInCPU = false;
	}

	bool Object3D::load (std::string fileLocationOld, int loadLocationEnum)
	{
		using namespace std;

		std::string fileLocation = fileLocationOld;
		FileSystem::toSpecialPath (&fileLocation);

		std::cout << "Loading \"" << fileLocation << "\"\n";
		ifstream modelFile (fileLocation, ios::binary);

		if (!modelFile)
		{
			std::cout << "Could not open \"" << fileLocation << "\"! :/\n";
			return false;
		}


		int loadLocation = loadLocationEnum;	
		//Determine where to load
		bool loadToCPU = (loadLocation >> 1) & 1;
		bool loadToGPU = (loadLocation >> 2) & 1;

		//get End and Beginning.
		 modelFile.seekg (0, ios::end);
		 unsigned size = (unsigned)modelFile.tellg();
		modelFile.seekg (0);



	
		//Read in counts
		char* memblock = new char [size]; //Reserve space.
	
		modelFile.read (memblock, size); //Read in EVERYTHING.

		unsigned vertexCount			 = *(unsigned int*)&(memblock[0]);
		unsigned vertexCollisionCount	 = *(unsigned int*)&(memblock[sizeof(unsigned)]);
		unsigned UVCount				 = *(unsigned int*)&(memblock[sizeof(unsigned)*2]);
		unsigned normalCount			 = *(unsigned int*)&(memblock[sizeof(unsigned)*3]);
		unsigned indicesCount			 = *(unsigned int*)&(memblock[sizeof(unsigned)*4]);

		UVCoords.clear();
		normals.clear();
		vertices.clear();
		collisionVertices.clear();
		indices.clear();


		vertices.reserve (UVCount);
		UVCoords.reserve (normalCount);
		normals. reserve (vertexCount);

		//Fill vectors from file
		unsigned floatStep = sizeof(float);


		unsigned startOfVertices = sizeof(unsigned)*5, endOfVertices = sizeof(unsigned)*5 + normalCount*sizeof(float);
		for (unsigned i = startOfVertices; i < endOfVertices; i += floatStep)
		{
		vertices.push_back (*(float*)&memblock[i]);
		}

		unsigned endOfUV = endOfVertices + UVCount*sizeof(float); //Suspicious <.<
		for (unsigned i = endOfVertices; i < endOfUV; i += floatStep)
		{
		UVCoords.push_back (*(float*)&memblock[i]);
		}

		unsigned endOfNormals = endOfUV + normalCount*sizeof(float);
		for (unsigned i = endOfUV; i < endOfNormals; i += floatStep)
		{
		normals.push_back (*(float*)&memblock[i]);
		}

		unsigned endOfverticesCollision = endOfNormals + vertexCollisionCount*sizeof(float);
		for (unsigned i = endOfNormals; i < endOfverticesCollision; i += floatStep)
		{
		collisionVertices.push_back (*(float*)&memblock[i]);
		}

		unsigned endOfIndices = endOfverticesCollision + indicesCount*sizeof(ElementIndexType), ElementIndexTypeStep = sizeof(ElementIndexType);
		for (unsigned i = endOfverticesCollision; i < endOfIndices; i += ElementIndexTypeStep)
		{
		indices.push_back (*(ElementIndexType*)&memblock[i]);
		}


		delete memblock;
		//


		vertexSize = vertices.size()*sizeof(GLfloat);
		UVSize     = UVCoords.size()*sizeof(GLfloat);
		normalSize = normals.size() *sizeof(GLfloat);
		indexSize  = indices.size()* sizeof(ElementIndexType);

		isInGPU = false;
		if (loadToGPU)
		{
		glEnableVertexAttribArray (0);
		glGenBuffers (1, &vertexBuffer);
		glBindBuffer (GL_ARRAY_BUFFER, vertexBuffer);
		glBufferData (GL_ARRAY_BUFFER, vertexSize, &vertices[0], GL_STATIC_DRAW);

		glGenBuffers (1, &elementBuffer);
		glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, elementBuffer);
		glBufferData (GL_ELEMENT_ARRAY_BUFFER, indexSize, &indices[0], GL_STATIC_DRAW);

		//glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, 0);

		glEnableVertexAttribArray (1);
		glGenBuffers (1, &UVBuffer);
		glBindBuffer (GL_ARRAY_BUFFER, UVBuffer);
		glBufferData (GL_ARRAY_BUFFER, UVSize, &UVCoords[0], GL_STATIC_DRAW);

		glEnableVertexAttribArray (2);
		glGenBuffers (1, &normalBuffer);
		glBindBuffer (GL_ARRAY_BUFFER, normalBuffer);
		glBufferData (GL_ARRAY_BUFFER, normalSize, &normals[0], GL_STATIC_DRAW);


		glBindBuffer (GL_ARRAY_BUFFER, vertexBuffer);
		glVertexAttribPointer (0, 3, GL_FLOAT, GL_FALSE, 0, 0);

		glBindBuffer (GL_ARRAY_BUFFER, UVBuffer);
		glVertexAttribPointer (1, 2, GL_FLOAT, GL_FALSE, 0, 0);

		glBindBuffer (GL_ARRAY_BUFFER, normalBuffer);
		glVertexAttribPointer (2, 3, GL_FLOAT, GL_FALSE, 0, 0);

		glBindBuffer (GL_ARRAY_BUFFER, 0);

		isInGPU = true;
		}


		isInCPU = true;
		if (!loadToCPU)
		{
		vertices.clear();
		UVCoords.clear();
		normals .clear();



		isInCPU = false;
		}


		else isInCPU = true;


		path = fileLocation;
		loaded = true;
	
		return true;
	}

	bool Object3D::inGPU ()
	{
		return isInGPU;
	}

	bool Object3D::inCPU ()
	{
		return isInGPU;
	}

	Object3DInstance* Object3D::createInstance ()
	{
	Object3DInstance* instance = new Object3DInstance (this);

	instance->setParent (this);
	instances.push_back (instance);

	return instance;
	}

	void Object3D::pushBackInstance  (Object3DInstance* newInstance)
	{
		instances.push_back (newInstance);
		newInstance->setParent(this);
	}
	void Object3D::popBackInstance ()
	{
		instances[instances.size()-1]->invalidate();
		instances.pop_back();
	}

	void Object3D::clear ()
	{
	loaded = false;
	vertexBuffer = 0;
	UVBuffer = 0;
	normalBuffer = 0;
	elementBuffer = 0;
	path.clear();
	vertexSize = 0;
	UVSize = 0;
	normalSize = 0;
	indexSize = 0;
	isInGPU = false;
	isInCPU = false;


	for (unsigned i = 0; i < instances.size(); i++)
	{
	instances[i]->invalidate ();
	}

	instances.clear();

	vertices.clear();
	UVCoords.clear();
	normals.clear();
	collisionVertices.clear();
	}
	
	void Object3D::detachInstance (unsigned position)
	{
		instances[position]->invalidate();
		instances.erase (instances.begin()+position, instances.begin()+position+1);
	}

	void Object3D::deleteInstance (unsigned position)
	{
		delete instances[position];
		instances.erase (instances.begin()+position, instances.begin()+position+1);
	}

	void Object3D::deleteAllInstances ()
	{
		for (unsigned i = 0; i < instances.size(); i++)
		{
			delete instances[i];
		}

		instances.clear();
	}

	unsigned Object3D::instanceCount ()
	{
		return instances.size();
	}


	std::string Object3D::getPath ()
	{
		return path;
	}

	inline GLuint Object3D::getVertexSize  ()
	{
		return vertexSize;
	}
	inline GLuint Object3D::getUVSize	   ()
	{
		return UVSize;
	}
	inline GLuint Object3D::getNormalSize  ()
	{
		return normalSize;
	}
	inline GLuint Object3D::getIndexSize   ()
	{
		return indexSize;
	}


	void Object3D::drawAll (Camera* camera)
	{
		for (unsigned i = 0; i < instances.size(); ++i)
		{
			instances[i]->draw(camera);
		}
	}




	void Object3DInstance::initialise ()
	{
	shader = 0;

	position.x = 0;
	position.y = 0;
	position.z = 0;

	rotation.x = 0;
	rotation.y = 0;
	rotation.z = 0;

	scale.x = 1;
	scale.y = 1;
	scale.z = 1;

	positionMat = glm::mat4 (1.0f);
	rotationMat = glm::mat4 (1.0f);
	scaleMat    = glm::mat4 (1.0f);

	computeModelMatrix ();
	matrixConstructed = true;

	tempLight.position = glm::vec3 (1.5,3.0,1.5);
	tempLight.intensity = 2.0f;
	tempLight.colour = glm::vec3 (1,1,1);

	parent = nullptr;

	isValid = false;

	collisionMask = 0;
	}


	Object3DInstance::Object3DInstance ()
{
	initialise ();
}

	Object3DInstance::Object3DInstance (Object3D* parent_)
	{
		initialise ();

		parent = parent_;
		isValid = true;
	}


	void Object3DInstance::setPosition (float x, float y, float z)
	{
	positionMat = glm::translate (glm::mat4(1.0f), glm::vec3 (x,y,z));

	position.x = x;
	position.y = y;
	position.z = z;

	matrix[3][0] = x;
	matrix[3][1] = y;
	matrix[3][2] = z;
	}

	void Object3DInstance::setRotation (float x, float y, float z)
	{
	//Prepare new rotation matrix
	rotation.x = x;
	rotation.y = y;
	rotation.z = z;

	rotationMat = glm::mat4(1.0f);
	rotationMat = glm::rotate (rotationMat, x, glm::vec3 (1,0,0));
	rotationMat = glm::rotate (rotationMat, y, glm::vec3 (0,1,0));
	rotationMat = glm::rotate (rotationMat, z, glm::vec3 (0,0,1));
	//

	matrixConstructed = false;
	}

	void Object3DInstance::setScale    (float x, float y, float z)
	{
	scaleMat = glm::scale (glm::mat4(1.0f), glm::vec3 (x,y,z));
	matrix = glm::scale (matrix, glm::vec3 (x,y,z));

	scale.x = x;
	scale.y = y;
	scale.z = z;
	}

	glm::vec3 Object3DInstance::getPosition ()
	{
		return position;
	}
	glm::vec3 Object3DInstance::getRotation ()
	{
		return rotation;
	}
	glm::vec3 Object3DInstance::getScale    ()
	{
		return scale;
	}

	Object3D* Object3DInstance::getParent ()
	{
		return parent;
	}


	inline void Object3DInstance::computeModelMatrix ()
	{
	matrix = positionMat * rotationMat * scaleMat; 
	}


	bool Object3DInstance::setShader (GLuint shaderID)
	{
	shader = shaderID;

	MVPID		     = glGetUniformLocation (shaderID, "MVP");
	MID			     = glGetUniformLocation (shaderID, "M");
	VID		         = glGetUniformLocation (shaderID, "V");
	lightPosID       = glGetUniformLocation (shaderID, "lightPositionWorldspace");
	cameraPosID      = glGetUniformLocation (shaderID, "cameraPositionWorldspace");
	lightIntensityID = glGetUniformLocation (shaderID, "lightIntensity");
	lightColourID    = glGetUniformLocation (shaderID, "lightColour");

	textureUniLoc	 = glGetUniformLocation (shader, "myTextureSampler");

	if (glErrorMessage ("Setting shader error: ", "object3DInstance::setShader") != GL_NO_ERROR) return false;

	return true;
	}

	bool Object3DInstance::setTexture (GLuint newTextureID)
	{
	textureID = newTextureID;
	return true;
	}
	void Object3DInstance::setParent (Object3D* parent_)
	{
		parent = parent_;
		isValid = true;
	}


	void Object3DInstance::draw (Camera* camera)
	{
	if (!parent->inGPU()) 
	{
		std::cout << "Attempting to draw object not in GPU!\n";
		return;
	}

	if (!matrixConstructed)
		{
		matrix = positionMat * rotationMat * scaleMat; 
		matrixConstructed = true;
		}

	

	

	MVP = projectionMatrix * camera->matrix * matrix;

	glUseProgram (shader);

	glUniformMatrix4fv (MVPID, 1, GL_FALSE, &MVP[0][0]);
	glUniformMatrix4fv (MID,   1, GL_FALSE, &matrix[0][0]);
	glUniformMatrix4fv (VID,   1, GL_FALSE, &camera->matrix[0][0]);
	glUniformMatrix4fv (VID,   1, GL_FALSE, &camera->matrix[0][0]);

	glUniform3f (lightPosID, tempLight.position[0], tempLight.position[1], tempLight.position[2]);
	glUniform3f (cameraPosID, camera->position[0], camera->position[1], camera->position[2]);

	glUniform3f	       (lightColourID, tempLight.colour[0], tempLight.colour[1], tempLight.colour[2]);
	glUniform1f        (lightIntensityID,  tempLight.intensity);


	

	/*
	glActiveTexture (GL_TEXTURE0);
	glBindTexture (GL_TEXTURE_2D, textureID);
	glUniform1i (textureID, 0);
	*/

	


     glDrawElements(
     GL_TRIANGLES,				  // mode
     parent->getIndexSize(),      // count
     ELEMENT_INDEX_TYPE,		  // type (In typedefs.h)
    0						   	  // element array buffer offset
                    );

	

	}

	bool Object3DInstance::valid ()
	{
		return isValid;
	}

	void Object3DInstance::invalidate ()
	{
		isValid = false;
		parent = nullptr;
	}
