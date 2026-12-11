#include "SceneHierarchy.h"
#include "../IMGUI_Docking/imgui.h"


void nothing_editor::SceneHierarchy::Update()
{

	if (enabled)
	{

		ImGui::Begin("Scene Hierarchy", &enabled, ImGuiWindowFlags_NoCollapse);


		for (auto& obj : *objectsVecPtr)
		{

			if (ImGui::Button(obj.name.c_str()))
			{

				printf("Obj name    : %s\n", obj.name.c_str());
				printf("Obj ID      : %llu\n", obj.ID);
				printf("Obj Position: X-%f = Y-%f = Z-%f\n", obj.position.x, obj.position.y, obj.position.z);
				printf("Obj Rotation: P-%f = Y-%f = R-%f\n", obj.rotation.x, obj.rotation.y, obj.rotation.z);


				for (auto& prop : obj.properties)
				{

					printf("Prop name : %s\n", prop.propName.c_str());
					printf("Prop type : %d\n", prop.type);
					printf("Prop value: %s\n", prop.propName.c_str());

				}

			}

		}


		ImGui::End();

	}

}
