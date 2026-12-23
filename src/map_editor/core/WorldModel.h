#pragma once
#include <cstdint>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>


namespace nothing_editor
{

	// SCOPO: Visualizzazione 3D degli oggetti editor
	struct WorldModel
	{

		uint32_t  VAO           = 0;
		uint32_t  VBO           = 0;
		uint32_t  EBO           = 0;
		uint32_t  textureID     = 0;
		uint32_t  verticesCount = 0;
		
	};


	WorldModel MakeCubeWorldModel(const std::string& texteureName, float width, float height, float depth, bool isDoubleTiled);
	void       UpdateCubeWorldModel(const WorldModel& wm, const std::string& textureName, float width, float height, float depth, bool isDoubleTiled);
	void       DeleteWorldModel(const WorldModel& wm);
	void       DrawWorldModel(const WorldModel& model);

}