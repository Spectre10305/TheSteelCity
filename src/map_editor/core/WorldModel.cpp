#include "WorldModel.h"
#include <glad/glad.h>
#include <stb_image.h>
#include <stdio.h>


// =================================================


nothing_editor::WorldModel nothing_editor::MakeCubeWorldModel(const std::string& texteureName, float width, float height, float depth, bool isDoubleTiled)
{

	float W = width;
	float H = height;
	float D = depth;


	float tileScale = isDoubleTiled ? 0.5f : 1.0f;


	float vertices[] =
	{

		// Stesso dell'engine...
		// FRONT (+Z)
		0.0f, 0.0f, D,     0.0f * tileScale, 0.0f * tileScale,
		W,    0.0f, D,     W * tileScale, 0.0f * tileScale,
		W,    H,    D,     W * tileScale, H * tileScale,
		0.0f, H,    D,     0.0f * tileScale, H * tileScale,


		// BACK (-Z)
		W,    0.0f, 0.0f,  0.0f * tileScale, 0.0f * tileScale,
		0.0f, 0.0f, 0.0f,  W * tileScale, 0.0f * tileScale,
		0.0f, H,    0.0f,  W * tileScale, H * tileScale,
		W,    H,    0.0f,  0.0f * tileScale, H * tileScale,


		// LEFT (-X)
		0.0f, 0.0f, 0.0f,  0.0f * tileScale, 0.0f * tileScale,
		0.0f, 0.0f, D,     D * tileScale, 0.0f * tileScale,
		0.0f, H,    D,     D * tileScale, H * tileScale,
		0.0f, H,    0.0f,  0.0f * tileScale, H * tileScale,


		// RIGHT (+X)
		W,    0.0f, D,     0.0f * tileScale, 0.0f * tileScale,
		W,    0.0f, 0.0f,  D * tileScale, 0.0f * tileScale,
		W,    H,    0.0f,  D * tileScale, H * tileScale,
		W,    H,    D,     0.0f * tileScale, H * tileScale,


		// TOP (+Y)
		0.0f, H,    D,     0.0f * tileScale, 0.0f * tileScale,
		W,    H,    D,     W * tileScale, 0.0f * tileScale,
		W,    H,    0.0f,  W * tileScale, D * tileScale,
		0.0f, H,    0.0f,  0.0f * tileScale, D * tileScale,


		// BOTTOM (-Y)
		0.0f, 0.0f, 0.0f,  0.0f * tileScale, 0.0f * tileScale,
		W,    0.0f, 0.0f,  W * tileScale, 0.0f * tileScale,
		W,    0.0f, D,     W * tileScale, D * tileScale,
		0.0f, 0.0f, D,     0.0f * tileScale, D * tileScale

	};


	unsigned int indices[] =
	{

		0, 1, 2,  2, 3, 0,        // front
		4, 5, 6,  6, 7, 4,        // back
		8, 9, 10, 10, 11, 8,      // left
		12, 13, 14, 14, 15, 12,   // right
		16, 17, 18, 18, 19, 16,   // top
		20, 21, 22, 22, 23, 20    // bottom

	};


	WorldModel res{};


    // MESH
	glGenVertexArrays(1, &res.VAO);
	glGenBuffers(1, &res.VBO);
	glGenBuffers(1, &res.EBO);
	glBindVertexArray(res.VAO);
	glBindBuffer(GL_ARRAY_BUFFER, res.VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, res.EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_DYNAMIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);


    // TEXTURE
    glGenTextures(1, &res.textureID);
    glBindTexture(GL_TEXTURE_2D, res.textureID);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);


    int texwidth;
    int texheight;
    int texnrChannels;


    stbi_set_flip_vertically_on_load(true);


    unsigned char* data = stbi_load(texteureName.c_str(), &texwidth, &texheight, &texnrChannels, 0);


    if (data)
    {

        if (texnrChannels == 3)
        {

            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, texwidth, texheight, 0, GL_RGB, GL_UNSIGNED_BYTE, data);

        }
        else
        {

            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texwidth, texheight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

        }

        
        glGenerateMipmap(GL_TEXTURE_2D);

    }
    else
    {

        printf("Failed to load texture");
        return WorldModel();

    }


    stbi_image_free(data);


	res.verticesCount = 36;


    return res;

}


// =================================================


void nothing_editor::UpdateCubeWorldModel(const WorldModel& wm, const std::string& textureName, float width, float height, float depth, bool isDoubleTiled)
{

	float W = width;
	float H = height;
	float D = depth;


	float tileScale = isDoubleTiled ? 0.5f : 1.0f;


	float vertices[] =
	{

		// Stesso dell'engine...
		// FRONT (+Z)
		0.0f, 0.0f, D,     0.0f * tileScale, 0.0f * tileScale,
		W,    0.0f, D,     W * tileScale, 0.0f * tileScale,
		W,    H,    D,     W * tileScale, H * tileScale,
		0.0f, H,    D,     0.0f * tileScale, H * tileScale,


		// BACK (-Z)
		W,    0.0f, 0.0f,  0.0f * tileScale, 0.0f * tileScale,
		0.0f, 0.0f, 0.0f,  W * tileScale, 0.0f * tileScale,
		0.0f, H,    0.0f,  W * tileScale, H * tileScale,
		W,    H,    0.0f,  0.0f * tileScale, H * tileScale,


		// LEFT (-X)
		0.0f, 0.0f, 0.0f,  0.0f * tileScale, 0.0f * tileScale,
		0.0f, 0.0f, D,     D * tileScale, 0.0f * tileScale,
		0.0f, H,    D,     D * tileScale, H * tileScale,
		0.0f, H,    0.0f,  0.0f * tileScale, H * tileScale,


		// RIGHT (+X)
		W,    0.0f, D,     0.0f * tileScale, 0.0f * tileScale,
		W,    0.0f, 0.0f,  D * tileScale, 0.0f * tileScale,
		W,    H,    0.0f,  D * tileScale, H * tileScale,
		W,    H,    D,     0.0f * tileScale, H * tileScale,


		// TOP (+Y)
		0.0f, H,    D,     0.0f * tileScale, 0.0f * tileScale,
		W,    H,    D,     W * tileScale, 0.0f * tileScale,
		W,    H,    0.0f,  W * tileScale, D * tileScale,
		0.0f, H,    0.0f,  0.0f * tileScale, D * tileScale,


		// BOTTOM (-Y)
		0.0f, 0.0f, 0.0f,  0.0f * tileScale, 0.0f * tileScale,
		W,    0.0f, 0.0f,  W * tileScale, 0.0f * tileScale,
		W,    0.0f, D,     W * tileScale, D * tileScale,
		0.0f, 0.0f, D,     0.0f * tileScale, D * tileScale

	};


	unsigned int indices[] =
	{

		0, 1, 2,  2, 3, 0,        // front
		4, 5, 6,  6, 7, 4,        // back
		8, 9, 10, 10, 11, 8,      // left
		12, 13, 14, 14, 15, 12,   // right
		16, 17, 18, 18, 19, 16,   // top
		20, 21, 22, 22, 23, 20    // bottom

	};


	glBindBuffer(GL_ARRAY_BUFFER, wm.VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

}


// =================================================


void nothing_editor::DeleteWorldModel(const WorldModel& wm)
{

}


// =================================================


void nothing_editor::DrawWorldModel(const WorldModel& model)
{

	glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, model.textureID);
    glBindVertexArray(model.VAO);
	glDrawElements(GL_TRIANGLES, model.verticesCount, GL_UNSIGNED_INT, 0);

}


// =================================================