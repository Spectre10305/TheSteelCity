#pragma once
#include <SDL3/SDL.h>
#include <string>
#include <vector>


#include "../windows/Viewport3DWindow.h"
#include "../windows/SceneHierarchy.h"
#include "EditorObject.h"


namespace nothing_editor
{

	// SCOPO: Gestione principale editor
	class Editor
	{

	public:

		bool Init();
		void Run();
		void Shutdown();

	private:

		SDL_Window*   window_    = nullptr;
		SDL_GLContext glContext_ = nullptr;
		bool          running_   = true;


		Viewport3DWindow viewport3D_;
		SceneHierarchy   hierarchy_;


		std::vector<EditorObject> currentSceneObjects;


		void UpdateMainMenuBar();

	};

}