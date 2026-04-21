#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

using namespace glm;

struct Transform {
public:
	Transform() = default;
	Transform(vec3& pos, vec3& rot, vec3& scale) {
		this->pos = pos;
		this->rot = rot;
		this->scale = scale;
	};

	void init(vec3& pos, vec3& rot, vec3& scale) {
		this->pos = pos;
		this->rot = rot;
		this->scale = scale;
	};

	inline mat4 getModel() const
	{
		mat4 potMat = glm::translate(pos);
		mat4 scaleMat = glm::scale(scale);

		mat4 rotX = rotate(rot.x, vec3(1.0, 0.0, 0.0));
		mat4 rotY = rotate(rot.y, vec3(0.0, 1.0, 0.0));
		mat4 rotZ = rotate(rot.z, vec3(0.0, 0.0, 1.0));

		glm::mat4 rotmat = rotX * rotY * rotZ;

		return potMat * rotmat * scaleMat;
	}

	inline void setPos(glm::vec3 pos) {
		this->pos = pos;
	}

	inline void setRot(glm::vec3 rot) {
		this->rot = rot;
	}

	inline void setScale(glm::vec3 scale) {
		this->scale = scale;
	}

	vec3 getPos() { return pos; }
	vec3 getRot() { return rot; }
	vec3 getScale() { return scale; }

private:
	vec3 pos;
	vec3 rot;
	vec3 scale;
};