#pragma once
#include "../core/EditorObject.h"
#include <vector>


namespace nothing_editor
{

	class SceneHierarchy
	{

	public:

		void Update();

		bool                       enabled       = true;
		std::vector<EditorObject>* objectsVecPtr = nullptr;

	};

}