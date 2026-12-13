#pragma once
#include "../core/EditorContext.h"


namespace nothing_editor
{

	// SCOPO: Gestione della barra principale dei tools (cubi, prop, entità...)
	class MapToolsWindow
	{

	public:

		void Update();


		EditorContext* ctx_ = nullptr;


	private:

		void CreateNewCube();

	};

}