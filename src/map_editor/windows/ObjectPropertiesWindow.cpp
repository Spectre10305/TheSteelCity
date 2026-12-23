#include "ObjectPropertiesWindow.h"
#include "../IMGUI_Docking/imgui.h"
#include "../IMGUI_Docking/imgui_stdlib.h"
#include <glm/gtc/type_ptr.hpp>
#include <algorithm>


// =================================================


void nothing_editor::ObjectPropertiesWindow::Update(uint64_t selectedObjIndex)
{

	if (enabled)
	{

		static float  winWidth  = 640;
		static float  winHeight = 480;
		static ImVec2 halfScrW  = ImVec2((float)ctx_->wWidth / 2.0f, (float)ctx_->wHeight / 2.0f);


		//ImGui::SetNextWindowPos(ImVec2(halfScrW.x, halfScrW.y), ImGuiCond_FirstUseEver);
		//ImGui::SetNextWindowSize(ImVec2(winWidth, winHeight), ImGuiCond_FirstUseEver);
		//ImGui::Begin("Selected object properties", &enabled, ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings);
		ImGui::Begin("Selected object properties", &enabled, ImGuiWindowFlags_NoCollapse);


		if (selectedObjIndex != -1)
		{

			auto& current = ctx_->currentSceneObjects.at(selectedObjIndex);


			ImGui::Text("Obj name    : %s", current.name.c_str());
			ImGui::Text("Obj ID      : %llu", current.ID);
			ImGui::Text("Obj Position: X-%f = Y-%f = Z-%f", current.position.x, current.position.y, current.position.z);
			ImGui::Text("Obj Rotation: P-%f = Y-%f = R-%f", current.rotation.x, current.rotation.y, current.rotation.z);


			ImGui::Separator();


			for (auto& [propName, propVal] : current.properties)
			{

				// Santo C++ moderno!
				std::visit([&](auto& val)
					{

						using T = std::decay_t<decltype(val)>;


						if constexpr (std::is_same_v<T, uint32_t>)
						{

							ImGui::InputInt(propName.c_str(), &val);

						}
						else if constexpr (std::is_same_v<T, uint64_t>)
						{

							ImGui::InputScalar(propName.c_str(), ImGuiDataType_U64, &val);

						}
						else if constexpr (std::is_same_v<T, float_t>)
						{

							ImGui::InputFloat(propName.c_str(), &val);

						}
						else if constexpr (std::is_same_v<T, double_t>)
						{

							ImGui::InputDouble(propName.c_str(), &val);

						}
						else if constexpr (std::is_same_v<T, bool>)
						{

							ImGui::Checkbox(propName.c_str(), &val);

						}
						else if constexpr (std::is_same_v<T, std::string>)
						{

							ImGui::InputText(propName.c_str(), &val);

						}
						else if constexpr (std::is_same_v<T, glm::vec2>)
						{

							ImGui::InputFloat2(propName.c_str(), glm::value_ptr(val));

						}
						else if constexpr (std::is_same_v<T, glm::vec3>)
						{

							ImGui::InputFloat3(propName.c_str(), glm::value_ptr(val));

						}


					}, propVal);

			}


			if (ImGui::Button("Update world model"))
			{

				if (current.type == EditorObjectType::Block3D)
				{

					float       width       = current.GetProperty<float>("Width").value();
					float       height      = current.GetProperty<float>("Height").value();
					float       depth       = current.GetProperty<float>("Depth").value();
					std::string textureName = current.GetProperty<std::string>("TextureName").value();

					/*
					for (auto& [pName, pVal] : current.properties)
					{

						if (pName == "Width")       { width       = std::get<float>(pVal);       }
						if (pName == "Height")      { height      = std::get<float>(pVal);       }
						if (pName == "Depth")       { depth       = std::get<float>(pVal);       }
						if (pName == "TextureName") { textureName = std::get<std::string>(pVal); }

					}
					*/
					

					nothing_editor::UpdateCubeWorldModel(current.worldModel, textureName, width, height, depth, false);

				}

			}

		}
		else
		{

			ImGui::Text("No selected object");

		}

		

		ImGui::End();

	}

}


// =================================================