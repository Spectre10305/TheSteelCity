#pragma once
#include <SDL3/SDL.h>


#include "../windows/Viewport3DWindow.h"
#include "../windows/SceneHierarchy.h"
#include "../windows/MapToolsWindow.h"
#include "EditorContext.h"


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
		const bool*   keys = nullptr;


		Viewport3DWindow       viewport3D_;
		SceneHierarchy         hierarchy_;
		MapToolsWindow         mapTools_;


		EditorContext ctx_;


		void UpdateMainMenuBar();
		void HandleKeyPress(SDL_Event& evt);

	};

}