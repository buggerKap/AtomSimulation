#pragma once
#define _USE_MATH_DEFINES
#include <cmath>
#include <glm\glm.hpp>
#include <GL\glew.h>
#include <string>
#include <iostream>
#include <vector>
#include "obj_loader.h"


#define _SPHERE_MIN_SECTOR_COUNT_ 2
#define _SPHERE_MIN_STACK_COUNT_ 2

struct Vertex
{
public:
	Vertex() = default;
	Vertex(const glm::vec3& pos, const glm::vec2& texCoord)
	{
		this->pos = pos;
		this->texCoord = texCoord;
	}


	//setters 
	void setPos(glm::vec3& pos) { this->pos = pos; }
	void setPos(float x, float y, float z) 
	{ 
		this->pos.x = x; 
		this->pos.y = y; 
		this->pos.z = z; 
	}
	void setTexCoords(glm::vec2& coords) { this->texCoord = coords; }
	void setTexCoords(float x, float y) 
	{ 
		this->texCoord.x = x; 
		this->texCoord.y = y; 
	}
	void setNormal(glm::vec3& normal) { this->normal = normal; }
	void setNormal(float x, float y, float z)
	{ 
		this->normal.x = x; 
		this->normal.y = y;
		this->normal.z = z; 
	}


	//getters 
	glm::vec3* GetPos() { return &pos; }
	glm::vec2* GetTexCoord() { return &texCoord; }
	glm::vec3* GetNormal() { return &normal; }

private:
	glm::vec3 pos;
	glm::vec2 texCoord;
	glm::vec3 normal;
};
struct Sphere
{
public: 
	Sphere() {};
	~Sphere() {};
	void Set(float radius, int count, int stacks );
	void Load();
	IndexedModel getModel() { return model; }
private:
	float radius {0};
	int sectorCount {0};
	int stackCount {0};

	IndexedModel model;


	std::vector<glm::vec3> vertices;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> indices;
	std::vector<glm::vec2> texCoords;

};

class Mesh
{
public:
	Mesh();
	~Mesh() {};
	void draw();
	void init(Vertex* vertices, unsigned numVertices, unsigned int* indices, unsigned numIndices);
	void load(const std::string& fileName);
	void initModel(const IndexedModel& model);
	
private:
	enum
	{
		POSITION_VERTEXBUFFER,
		TEXCOORD_VB,
		NORMAL_VB,
		INDEX_VB,
		NUM_BUFFERS
	};

	GLuint vertexArrayObject;
	GLuint vertexArrayBuffers[NUM_BUFFERS]; // create our array of buffers
	unsigned int drawCount; //how much of the VBO's we want to draw
};

