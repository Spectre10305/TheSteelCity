#pragma once
#include <cstdint>


namespace nothing_editor
{

	class Viewport3DWindow
	{

	public:

		void Init();
		void Update();


		bool enabled = true;


		uint32_t framebufferWidth   = 1920;
		uint32_t framebufferHeight  = 1080;
		uint32_t framebuffer        = 0;
		uint32_t textureColorBuffer = 0;
		uint32_t rbo                = 0;


		uint32_t quadVAO       = 0;
		uint32_t quadVBO       = 0;
		uint32_t shaderProgram = 0;

	};

}