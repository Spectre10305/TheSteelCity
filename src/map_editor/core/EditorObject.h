#pragma once
#include <glm/glm.hpp>
#include <cstdint>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <variant>


namespace nothing_editor
{

	// =================================================


	using EditorObjectProperty = std::variant<

		uint32_t,
		uint64_t,
		float_t,
		double_t,
		bool,
		std::string,
		glm::vec2,
		glm::vec3>;
	

	class EditorObject
	{

	public:

		uint64_t    ID       = 0;
		std::string name     = "";
		glm::vec3   position = glm::vec3(0.0f);
		glm::vec3   rotation = glm::vec3(0.0f);


		std::unordered_map<std::string, EditorObjectProperty> properties {};

	};


	// =================================================

}