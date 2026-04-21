#version 330 core

out vec4 FragColor;

in Vertex_Data{
    vec2 tC;
	vec3 Normal;
	vec3 Position;
} vs_in;

uniform float reflectionStrength;
uniform samplerCube skybox;
uniform sampler2D text;
uniform vec3 cameraPos;


void main()
{             
    vec3 I = normalize(vs_in.Position + cameraPos);
    vec3 R = reflect(I, normalize(vs_in.Normal));
    
    vec4 skyboxColor = vec4(texture(skybox,R).rgb,reflectionStrength); 
    vec4 textureDiffure = texture(text,vs_in.tC);

    FragColor = skyboxColor * textureDiffure;
}
