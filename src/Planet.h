#pragma once
#include"Mesh.h"
#include"Transform.h"
#include "Texture.h"


struct Planet{
public:
	Planet() = default;
	void init(Mesh& mesh, Transform& transform, Texture& texture)
	{
		this->mesh = &mesh;
		this->transform = &transform;
		this->texutre = &texture;
	};

	void draw()
	{
		mesh->draw();
	}
private:
	Mesh* mesh;
	Transform* transform;
	Texture* texutre;
	
};
