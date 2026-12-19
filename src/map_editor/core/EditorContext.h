#pragma once
#include <vector>
#include "EditorObject.h"


namespace nothing_editor
{

	// SCOPO: Contesto editor per recuperare dati utili
	struct EditorContext
	{

		// Dim. finestra principale
		int wWidth = 1440;
		int wHeight = 900;


		std::vector<EditorObject> currentSceneObjects;
		int64_t                   selectedObjectIndex = -1; // -1 è "non selezionato" o "invalido"
		uint64_t                  objectIndex         = 0; // Viene convertito in stringa e aggiunto al nome di ogni nuovo oggetto


		bool moveCamForward  = false;
		bool moveCamBackward = false;
		bool moveCamLeft     = false;
		bool moveCamRight    = false;
		bool rotateCamUp     = false;
		bool rotateCamDown   = false;
		bool rotateCamLeft   = false;
		bool rotateCamRight  = false;

	};

}