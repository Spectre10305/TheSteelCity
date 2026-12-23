#pragma once
#include <cstdint>
#include "../core/EditorContext.h"
#include "../core/WorldModel.h"


namespace nothing_editor
{

	class Viewport3DWindow
	{

	public:

		void Init();
		void Update3D();
		void Update();


		bool enabled = true;


		EditorContext* ctx_;


	private:

		glm::vec2 winSz              = glm::vec2(100.0f);
		uint32_t  framebufferWidth   = 1920;
		uint32_t  framebufferHeight  = 1080;
		uint32_t  framebuffer        = 0;
		uint32_t  textureColorBuffer = 0;
		uint32_t  rbo                = 0;
		uint32_t  shaderProgram      = 0;
		glm::mat4 view               = glm::mat4(1.0);
		glm::mat4 proj               = glm::mat4(1.0);
		glm::vec3 camPosition        = glm::vec3(0.0f, 0.0f, 3.0f);
		glm::vec3 camRotation        = glm::vec3(0.0f, 0.0f, -1.0f);
		glm::vec3 camUp              = glm::vec3(0.0f, 1.0f, 0.0f);
		float     snap               = 0.5f;
		float     camSpeed           = 0.05f;
		float     camSens            = 1.0f;
		float     camFOV             = 60.0f;
		float     camNear            = 0.1f;
		float     camFar             = 100.0f;


		bool showGrid = true;
		bool showAxis = true;

	};

}