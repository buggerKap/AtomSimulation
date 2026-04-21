#include "Mesh.h"

Mesh::Mesh() {
	drawCount = NULL;
}
void Mesh::init(Vertex* vertices, unsigned numVertices, unsigned int* indices, unsigned numIndices) {
	IndexedModel model;
	for (unsigned i = 0; i < numVertices; i++) {
		model.positions.push_back(*vertices[i].GetPos());
		model.texCoords.push_back(*vertices[i].GetTexCoord());
		model.normals.push_back(*vertices[i].GetNormal());
	}

	for (unsigned i = 0; i < numIndices; i++) {
		model.indices.push_back(indices[i]);
	}
	initModel(model);
}


void Mesh::load(const std::string& fileName) {
	IndexedModel model = OBJModel(fileName).ToIndexedModel();
	initModel(model);
}

void Sphere::Set(float radius, int count, int stacks) {
	this->radius = radius;
	this->stackCount = stacks < _SPHERE_MIN_STACK_COUNT_ ?
		_SPHERE_MIN_STACK_COUNT_ : stacks; //prevent the runtime error
	this->sectorCount = count < _SPHERE_MIN_SECTOR_COUNT_ ?
		_SPHERE_MIN_SECTOR_COUNT_ : count;

}

void Sphere::Load() {


	//coordinates for the sphere
	float x, y, z, xy;
	float nx, ny, nz, lengthInv = 1.0f / radius;
	//variable texture coords
	float s, t;

	float _sectorStep = 2 * M_PI / sectorCount;
	float _stackStep = M_PI / stackCount;
	float _sectorAngle, _stackAngle;

	//loop for vertex coordinates
	for (int i = 0; i <= stackCount; ++i) {
		_stackAngle = M_PI / 2 - i * _stackStep;
		xy = radius * cosf(_stackAngle);
		z = radius * sin(_stackAngle);


		//add (sector step + 1) vectices per stack
		for (int j = 0; j <= sectorCount; ++j)
		{
			_sectorAngle = j * _sectorStep;

			x = xy * cosf(_sectorAngle);
			y = xy * sinf(_sectorAngle);
			glm::vec3 pos = glm::vec3(x,y,z);
			model.positions.push_back(pos);


			nx = x * lengthInv;
			ny = y * lengthInv;
			nz = z * lengthInv;
			glm::vec3 nor = glm::vec3(nx, ny, nz);
			model.normals.push_back(nor);

			s = (float)j / sectorCount;
			t = (float)i / stackCount;
			glm::vec2 tex = glm::vec2(s, t);

			model.texCoords.push_back(tex);

		}
	}

	//k1--k1+1
	//|  / |
	//| /  |
	//k2--k2-1
	unsigned int k1, k2;
	for (int i = 0; i < stackCount; ++i) {

		k1 = i * (sectorCount + 1);
		k2 = k1 + sectorCount + 1;

		for (int j = 0; j < sectorCount; ++j, ++k1, ++k2) 
		{
			//2 triangles per sector (except the first and last)
			if (i != 0) {
				model.indices.push_back(k1);
				model.indices.push_back(k2);
				model.indices.push_back(k1 +1);

			}

			if (i != (stackCount - 1)) {
				model.indices.push_back(k1 + 1);
				model.indices.push_back(k2);
				model.indices.push_back(k2 + 1);
			}
		}
	}

}


void Mesh::initModel(const IndexedModel& model) {
	drawCount = model.indices.size();

	glGenVertexArrays(1, &vertexArrayObject); //generate a vertex array and store it in the VAO
	glBindVertexArray(vertexArrayObject); //bind the VAO (any operation that works on a VAO will work on our bound VAO - binding)

	glGenBuffers(4, vertexArrayBuffers); //generate our buffers based of our array of data/buffers - GLuint vertexArrayBuffers[NUM_BUFFERS];

	glBindBuffer(GL_ARRAY_BUFFER, vertexArrayBuffers[POSITION_VERTEXBUFFER]); //tell opengl what type of data the buffer is (GL_ARRAY_BUFFER), and pass the data
	glBufferData(GL_ARRAY_BUFFER, model.positions.size() * sizeof(model.positions[0]), &model.positions[0], GL_STATIC_DRAW); //move the data to the GPU - type of data, size of data, starting address (pointer) of data, where do we store the data on the GPU (determined by type)
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glBindBuffer(GL_ARRAY_BUFFER, vertexArrayBuffers[TEXCOORD_VB]); //tell opengl what type of data the buffer is (GL_ARRAY_BUFFER), and pass the data
	glBufferData(GL_ARRAY_BUFFER, model.texCoords.size() * sizeof(model.texCoords[0]), &model.texCoords[0], GL_STATIC_DRAW); //move the data to the GPU - type of data, size of data, starting address (pointer) of data, where do we store the data on the GPU
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 0, 0);

	glBindBuffer(GL_ARRAY_BUFFER, vertexArrayBuffers[NORMAL_VB]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(model.normals[0]) * model.normals.size(), &model.normals[0], GL_STATIC_DRAW);
	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 0, 0);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vertexArrayBuffers[INDEX_VB]); //tell opengl what type of data the buffer is (GL_ARRAY_BUFFER), and pass the data
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, model.indices.size() * sizeof(model.indices[0]), &model.indices[0], GL_STATIC_DRAW); //move the data to the GPU - type of data, size of data, starting address (pointer) of data, where do we store the data on the GPU

	glBindVertexArray(0); // unbind our VAO

	std::cout << "mesh Loaded" << std::endl;
}

void Mesh::draw() {
	//bind our vao
	glBindVertexArray(vertexArrayObject);

	//draw elements
	glDrawElements(GL_TRIANGLES, drawCount, GL_UNSIGNED_INT, 0);

	//unbind our vao
	glBindVertexArray(0);

}
