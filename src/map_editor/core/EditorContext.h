#pragma once
#include <vector>
#include "EditorObject.h"


namespace nothing_editor
{

	// SCOPO: Contesto editor per recuperare dati utili
	struct EditorContext
	{

		std::vector<EditorObject> currentSceneObjects;
		uint64_t objectIndex = 0;

	};

}