#pragma once
#include <glm/glm.hpp>
#include <cstdint>
#include <string>
#include <sstream>
#include <vector>


namespace nothing_editor
{

	// =================================================


	enum class EditorObjPropType
	{

		None,
		Int32,
		Int64,
		Float,
		Double,
		String,
		Bool

	};


	// =================================================


	struct EditorObjectProperty
	{

		std::string       propName = "";
		std::string       value    = "";
		EditorObjPropType type     = EditorObjPropType::Int32;


		EditorObjectProperty(const std::string& name, const std::string& val, EditorObjPropType t)
		{

			propName = name;
			value    = val;
			type     = t;

		}

	};


	// =================================================


	class EditorObject
	{

	public:

		uint64_t                          ID         = 0;
		std::string                       name       = "";
		glm::vec3                         position   = glm::vec3(0.0f);
		glm::vec3                         rotation   = glm::vec3(0.0f);
		std::vector<EditorObjectProperty> properties {};

	};


	// =================================================


	// TODO..
	template <typename T>
	T GetPropertyAs(const std::string& s)
	{

		std::stringstream ss{ s };
		T res;
		ss >> res;
		return res;

	}
	
	
	// =================================================


}