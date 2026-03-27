#version 330 core

in vec3 vertex;
in vec3 normal;

in vec3 matamb;
in vec3 matdiff;
in vec3 matspec;
in float matshin;

//out vec3 fcolor;

uniform mat4 proj;
uniform mat4 view;
uniform mat4 TG;

out vec3 mat_amb;
out vec3 mat_diff;
out vec3 mat_spec;
out float mat_shin;


out vec3 Vertex;
out vec3 normalSCO;

void main()
{

    mat_amb = matamb;
    mat_diff = matdiff;
    mat_spec = matspec;
    mat_shin = matshin;

    Vertex = vertex;

    mat3 NormalMatrix = transpose(inverse(mat3(view*TG))); // càlcul de la normal

    normalSCO = normalize(NormalMatrix*normal);

    gl_Position = proj * view * TG * vec4 (vertex, 1.0);
}
