#version 460 core

in vec2 texCoord;
out vec4 fragColor;

void main()
{
	fragColor = vec4(texCoord, 0.0f, 1.0f);
}
