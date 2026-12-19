#pragma once
#include "../core/EditorContext.h"


namespace nothing_editor
{

	class ObjectPropertiesWindow
	{

	public:

		void Update(uint64_t selectedObjIndex);


		bool           enabled = true;
		EditorContext* ctx_    = nullptr;

	};

}