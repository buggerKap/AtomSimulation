#include "Shader.h"

void Shader::Bind() {
	glUseProgram(shaderID);
}

void Shader::Init(const std::string& vert, const std::string& frag) {
	shaderID = glCreateProgram(); //shader program reference for opengl
	shaders[0] = CreateShader(LoadShader(vert), GL_VERTEX_SHADER);
	shaders[1] = CreateShader(LoadShader(frag), GL_FRAGMENT_SHADER);

	for (unsigned int i = 0; i < NUM_SHADERS; i++) {
		glAttachShader(shaderID, shaders[i]);// attach the total allocated amount of shaders
	}

	//bind and attach attribute location
	glBindAttribLocation(shaderID,0,"VERTEX_POSITION");//position 
	glBindAttribLocation(shaderID,1,"TEX_COORDS");//tex coordinates
	glBindAttribLocation(shaderID,2,"SUR_NORMALS");//normals

	//link shader program
	glLinkProgram(shaderID);
	CheckForErrors(shaderID, GL_LINK_STATUS, true, "ERROR LINKING FAILED " );//if shader fail's linking print error to screen

	//validate shader program
	glValidateProgram(shaderID);
	CheckForErrors(shaderID, GL_VALIDATE_STATUS, true, "ERROR FAILED VALIDATION" );

	uniforms[TRANSFORM_U] = glGetUniformLocation(shaderID,"transform");
}

//void Shader::Update(Transform& transform, Camera& camera)
//{
//	glm::mat4 mvp = camera.getViewProjection() * transform.GetModel();
//	glUniformMatrix4fv(uniforms[TRANSFORM_U], 1, GLU_FALSE, &mvp[0][0]);
//}


void Shader::CheckForErrors(GLuint shader, GLuint flag, bool isProgram, const std::string& errorMessage) {
	GLint success = 0;
	GLchar error[1024] = { 0 };

	if (isProgram)
		glGetProgramiv(shader, flag, &success);
	else
		glGetShaderiv(shader, flag, &success);

	if (success == GL_FALSE)
	{
		if (isProgram)
			glGetProgramInfoLog(shader, sizeof(error), NULL, error);
		else
			glGetShaderInfoLog(shader, sizeof(error), NULL, error);

		std::cerr << errorMessage << ": '" << error << "'" << std::endl;
	}
}

GLuint Shader::CreateShader(const std::string& file, unsigned type) {
	GLuint shader = glCreateShader(type);
	if (shader == 0)
	{
		std::cerr << "shader creation failed" << std::endl;
		__debugbreak();
	}

	const GLchar* stringSource[1];
	stringSource[0] = file.c_str();

	GLint lenghts[1];
	lenghts[0] = file.length();

	glShaderSource(shader,1,stringSource,lenghts); //converts the c-strings into shader code
	glCompileShader(shader);//compile shader 
	return shader;
}

std::string Shader::LoadShader(const std::string& FileName) {
	std::ifstream file;
	file.open((FileName).c_str());

	std::string output;
	std::string line;

	if (file.is_open()) 
	{
		while (file.good()) 
		{
			getline(file, line);
			output.append(line + "\n"); //read in the file
		}
		
	}
	else
	{
		std::cerr << "Unable to load shader: " << FileName << std::endl;
	}
	
	return output; 
}


Shader::~Shader()
{
	for (unsigned int i = 0; i < NUM_SHADERS; i++)
	{
		glDetachShader(shaderID, shaders[i]); //detach shader from program
		glDeleteShader(shaders[i]); //delete the sahders
	}
	
	glDeleteProgram(shaderID); // delete the program
}
