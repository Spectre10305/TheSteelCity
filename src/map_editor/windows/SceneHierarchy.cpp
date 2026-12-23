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

		ImGui::Begin("Scene Hierarchy", &enabled, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoBringToFrontOnFocus);


		ImVec2 winSz = ImGui::GetContentRegionAvail();


		ImGui::Text("World Objects");
		

		if (ImGui::BeginListBox("##", ImVec2(winSz.x, winSz.y - 50)))
		{

			for (size_t idx = 0; idx < ctx_->currentSceneObjects.size(); ++idx)
			{

				auto& obj = ctx_->currentSceneObjects[idx];
				//bool isSelected = (ctx_->selectedObjectIndex == idx);


				ImGui::PushID(static_cast<int>(idx));


				if (ImGui::Selectable(obj.name.c_str()))
				{

					ctx_->selectedObjectIndex = idx;


					/*
					if (!objProps.enabled)
					{

						objProps.enabled = true;

					}
					*/

				}


				ImGui::PopID();

			}


			ImGui::EndListBox();

		}

		
		if (ImGui::Button("DELETE EVERYTHING", ImVec2(winSz.x, 0)))
		{

			ctx_->currentSceneObjects.clear();
			ctx_->selectedObjectIndex = -1;

		}

		
		ImGui::End();


		objProps.Update(ctx_->selectedObjectIndex);

	}

}


// =================================================