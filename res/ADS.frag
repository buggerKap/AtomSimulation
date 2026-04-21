#version 330

out vec4 fragColor;
uniform vec3 lightPos;
uniform vec3 viewPos;
uniform	vec3 lightColor;
uniform	sampler2D textureDiffuse;

in vec3 Normal;
in vec3 fragPos;
in vec2 TC;
void main(){
	//ambient calculation
	float ambientStrength = 0.1;

	vec3 color = texture2D(textureDiffuse,TC).rgb;
	vec3 ambient = ambientStrength * color;

	//diffuse calculation

	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(lightPos - fragPos);

	float diff = max(dot(norm, lightDir),0.0);
	vec3 diffuse = diff * lightColor;
	
	//specular calculation
	float specularStrength = 0.25;

	vec3 viewDir = normalize(viewPos - fragPos);
	vec3 reflectionDir = reflect(-lightDir, norm);

	float spec = pow(max(dot(viewDir,reflectionDir),0.0), 16);
	vec3 specular = specularStrength * spec * lightColor;


	vec3 result = ambient + diffuse + specular;
	fragColor = vec4(result,1.0);
}
