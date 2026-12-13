#include "SceneHierarchy.h"
#include "../IMGUI_Docking/imgui.h"
#include <variant> // std::get
#include <type_traits>
#include <string>


// =================================================


void nothing_editor::SceneHierarchy::Update()
{

	if (enabled)
	{

		ImGui::Begin("Scene Hierarchy", &enabled, ImGuiWindowFlags_NoCollapse);


		ImVec2 winSz = ImGui::GetContentRegionAvail();


		ImGui::Text("World Objects");
		ImGui::BeginListBox("##", ImVec2(winSz.x, winSz.y - 50));


		for (auto& obj : ctx_->currentSceneObjects)
		{

			if (ImGui::Selectable(obj.name.c_str()))
			{

				printf("Obj name    : %s\n", obj.name.c_str());
				printf("Obj ID      : %llu\n", obj.ID);
				printf("Obj Position: X-%f = Y-%f = Z-%f\n", obj.position.x, obj.position.y, obj.position.z);
				printf("Obj Rotation: P-%f = Y-%f = R-%f\n", obj.rotation.x, obj.rotation.y, obj.rotation.z);


				for (auto& prop : obj.properties)
				{

					printf("%s", prop.first.c_str());
					//printf("Prop value: %s\n", std::get(prop.second));


					// Santo C++ moderno!
					std::visit([](auto& val)
						{

							using T = std::decay_t<decltype(val)>;


							if constexpr (std::is_same_v<T, uint32_t>)
							{

								printf(" : %u (INT32)\n", val);

							}
							else if constexpr (std::is_same_v<T, uint64_t>)
							{

								printf(" : %llu (INT64)\n", val);

							}
							else if constexpr (std::is_same_v<T, float_t>)
							{

								printf(" : %f (SINGLE)\n", val);

							}
							else if constexpr (std::is_same_v<T, double_t>)
							{

								printf(" : %lf (DOUBLE)\n", val);

							}
							else if constexpr (std::is_same_v<T, bool>)
							{


								std::string printVal = val ? "True" : "False";
								printf(" : %s\n", printVal.c_str());


							}
							else if constexpr (std::is_same_v<T, std::string>)
							{

								std::string value = val;
								printf(" : %s\n", value.c_str());


							}
							else if constexpr (std::is_same_v<T, glm::vec2>)
							{

								glm::vec2 value = val;
								printf(" : [%f, %f]\n", value.x, value.y);


							}
							else if constexpr (std::is_same_v<T, glm::vec3>)
							{

								glm::vec3 value = val;
								printf(" : [%f, %f, %f]\n", value.x, value.y, value.z);


							}


						}, prop.second);

				}

			}

		}


		ImGui::EndListBox();

		
		if (ImGui::Button("DELETE EVERYTHING", ImVec2(winSz.x, 0)))
		{

			ctx_->currentSceneObjects.clear();

		}


		ImGui::End();

	}

}


// =================================================