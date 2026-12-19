#pragma once
#include "../core/EditorContext.h"
#include "ObjectPropertiesWindow.h"


namespace nothing_editor
{

	class SceneHierarchy
	{

	public:

		void Update();

		bool           enabled = true;
		EditorContext* ctx_    = nullptr;


		ObjectPropertiesWindow objProps;

	};

}