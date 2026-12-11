#include "Viewport3DWindow.h"
#include "../IMGUI_Docking/imgui.h"

void nothing_editor::Viewport3DWindow::Update()
{

	if (enabled)
	{

		ImGui::Begin("Viewport 3D", &enabled, ImGuiWindowFlags_NoCollapse);
		ImGui::End();

	}

}
