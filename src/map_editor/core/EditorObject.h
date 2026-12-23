#pragma once
#include <glm/glm.hpp>
#include <cstdint>
#include <string>
#include <vector>
#include <variant>
#include <optional>
#include "WorldModel.h"


namespace nothing_editor
{

	// =================================================


	enum class EditorObjectType
	{

		Block3D,
		Entity

	};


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

		uint64_t         ID          = 0;
		std::string      name        = "";
		EditorObjectType type        = EditorObjectType::Block3D;
		glm::vec3        position    = glm::vec3(0.0f);
		glm::vec3        rotation    = glm::vec3(0.0f);
		glm::mat4        modelMatrix = glm::mat4(1.0f); // NON MODIFICARE se non è in codice di rendering
		WorldModel       worldModel  {};


		std::vector<std::pair<std::string, EditorObjectProperty>> properties{};


		template<typename T>
		void SetProperty(const std::string& propName, T newVal)
		{

			for (auto& [pName, pVal] : this->properties)
			{

				if (pName == propName)
				{

					pVal = newVal;
					break;

				}

			}

		}


		template<typename T>
		std::optional<T> GetProperty(const std::string& propName)
		{

			for (const auto& [pName, pVal] : this->properties)
			{

				if (pName == propName)
				{

					if (const T* value = std::get_if<T>(&pVal))
					{

						return *value;

					}
					

					return std::nullopt;

				}

			}


			return std::nullopt;

		}

	};

}