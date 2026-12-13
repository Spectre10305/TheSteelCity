#pragma once
#include "../core/EditorContext.h"


namespace nothing_editor
{

	class SceneHierarchy
	{

	public:

		void Update();

		bool           enabled = true;
		EditorContext* ctx_    = nullptr;

	};

}