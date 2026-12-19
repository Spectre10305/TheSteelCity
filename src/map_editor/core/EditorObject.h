#pragma once
#include <glm/glm.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include <variant>
#include "WorldModel.h"


namespace nothing_editor
{

	// =================================================


	using EditorObjectProperty = std::variant<

		int32_t,
		int64_t,
		float_t,
		double_t,
		bool,
		std::string,
		glm::vec2,
		glm::vec3>;
	

	class EditorObject
	{

	public:

		uint64_t    ID          = 0;
		std::string name        = "";
		glm::vec3   position    = glm::vec3(0.0f);
		glm::vec3   rotation    = glm::vec3(0.0f);
		glm::mat4   modelMatrix = glm::mat4(1.0f); // NON MODIFICARE se non è in codice di rendering
		WorldModel  worldModel  {};


		std::vector<std::pair<std::string, EditorObjectProperty>> properties {};

	};


	// =================================================

}