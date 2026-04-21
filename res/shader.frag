#version 330 core

out vec4 fragColor;
in vec2 texCoords;
uniform sampler2D planet_DiffuseTexture;
//uniform sampler2D planet_Clouds;

void main(){
	//fragColor = mix(texture(planet_DiffuseTexture, texCoords),texture(planet_Clouds, texCoords), .4);
	fragColor = texture(planet_DiffuseTexture, texCoords);
}

