#include "render.h"

#include <glad/glad.h>
#include <imgui.h>
#include <utils/shader.h>

#include "state.h"

void Render::Init()
{
	// ### Fullscreen quad data ###
	float vertices[] = {
		-1.0f, -1.0f,   0.0f, 0.0f,
		-1.0f, +1.0f,   0.0f, 1.0f,
		+1.0f, -1.0f,   1.0f, 0.0f,
		+1.0f, +1.0f,   1.0f, 1.0f,
	};

	unsigned indices[] = {
		2, 1, 0,
		3, 1, 2
	};

	unsigned VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);

	unsigned VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, false, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, false, 4 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	unsigned EBO;
	glGenBuffers(1, &EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
	// ###

	glClearColor(0, 0, 0, 1);
	g.shaders["default"] = new Shader({ "shd/default.vert", "shd/default.frag" });
}

void Render::Close()
{
	for(auto it : g.shaders)
	{
		Shader* shader = it.second;
		delete shader;
	}
}

void Render::Update()
{
	ImGui::Text("%.2f ms, %.2f fps", g.deltaTime * 1000, 1/g.deltaTime);
	glClear(GL_COLOR_BUFFER_BIT);

	Shader* shader = g.shaders["default"];
	shader->Use();
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);
}
