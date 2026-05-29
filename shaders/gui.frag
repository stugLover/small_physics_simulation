#version 330 core

uniform sampler2D tex;
uniform float transparency = 1.0f;

in vec2 TexCoords;

out vec4 FragColor;

void main()
{
    FragColor = texture(tex, TexCoords) * vec4(1.0, 1.0, 1.0, transparency);
}
