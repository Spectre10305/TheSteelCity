#include "UserInterface.h"
#include "../graphics/IMGUI/imgui.h"
#include "../graphics/IMGUI/imgui_impl_sdl3.h"
#include "../graphics/IMGUI/imgui_impl_opengl3.h"
#include "../graphics/RenderManager.h"
#include "../utils/Log.h"
#include "../utils/MemCheck.h"
#include "../utils/Map.h"
#include "../utils/RandomGen.h"
#include "UIStyleHelper.h"
#include <glad/glad.h>
#include <stb_image.h>
#include "../core/WindowManager.h"
#include "../core/InputManager.h"
#include "../core/Filesystem.h"
#include "../core/SceneManager.h"
#include "../core/LocalizationManager.h"
#include "../audio/AudioManager.h"
#include "../game/components/UIDebugValues.h"
#include "../game/components/UISharedValues.h"
#include <string>
#include <tweeny/tweeny.h>
#include <glm/gtc/type_ptr.hpp> // glm::value_ptr


//=============================================================


void nothing::UserInterface::Init(EngineContext& ctx)
{
	
	ctx_ = &ctx;
	

	// INIT IMGUI
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGui_ImplSDL3_InitForOpenGL(ctx_->windowManager->GetWindowPtr(), ctx_->windowManager->GetGLContext());
	ImGui_ImplOpenGL3_Init();


#pragma region STILE_DEFAULT


	// Stile grigio di default
	ImGuiStyle& s = ImGui::GetStyle();
	s.FontScaleMain = fontScaleBase;


	s.Colors[ImGuiCol_WindowBg] = ImVec4(0.15f, 0.15f, 0.15f, 1.0f);
	s.Colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.0f);
	s.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.20f, 0.20f, 0.20f, 1.0f);


	s.Colors[ImGuiCol_Button] = ImVec4(0.05f, 0.05f, 0.05f, 1.0f);
	s.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
	s.Colors[ImGuiCol_ButtonActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


	s.Colors[ImGuiCol_Header] = ImVec4(0.572f, 0.572f, 0.572f, 0.310f);
	s.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
	s.Colors[ImGuiCol_HeaderActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


	s.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.05f, 0.05f, 0.05f, 1.0f);
	s.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
	s.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


	s.Colors[ImGuiCol_FrameBg] = ImVec4(0.320f, 0.320f, 0.320f, 0.540f);
	s.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.458f, 0.458f, 0.458f, 0.786f);
	s.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.692f, 0.692f, 0.692f, 0.682f);


	s.Colors[ImGuiCol_CheckMark] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
	s.Colors[ImGuiCol_SliderGrab] = ImVec4(0.537f, 0.537f, 0.537f, 0.800f);
	s.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.567f, 0.567f, 0.567f, 1.0f);


	ImGuiIO& io = ImGui::GetIO();
	auto rootPath = ctx_->filesystem->GetRootPath();
	auto fontPath = rootPath + "\\assets\\engine\\fonts\\SourceCodePro-Regular.ttf";
	defaultFont = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 25.0f);
	consoleFont = io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 20.0f);
	io.IniFilename = ""; // Togliamo il file .INI


	// Imposta i flags che servono per le finestre principali del menu e HUD di gioco, in modo da non
	// avere bordi, titoli, scrollbars, ecc.
	flags =
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoNavFocus |
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoBringToFrontOnFocus;


#pragma endregion


	currentStyle = NOTHING_WINSTYLE_TECH;


	// Texture UI
	uiTexture_Logo        = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("tex_ui_logo.png").c_str(),          false, GL_LINEAR);
	uiTexture_Health      = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("tex_ui_health_symbol.png").c_str(), false, GL_LINEAR);
	uiTexture_NothingLogo = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("nothing_logo.png").c_str(),         true,  GL_LINEAR);
	uiTexture_MenuOverlay = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("tex_ui_menu_overlay.png").c_str(),  false,  GL_NEAREST);


	uiTexture_MenuAnim1   = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("tex_ui_landscape_1.png").c_str(),             true,  GL_NEAREST);
	uiTexture_MenuAnim2   = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("tex_ui_landscape_2.png").c_str(),             true,  GL_NEAREST);
	uiTexture_MenuAnim3   = CreateUITexture(ctx_->filesystem->GetTexturePathFromName("tex_ui_cityscape_placeholder.png").c_str(),   true,  GL_NEAREST);


	// Inizializza i tween per le animazioni del menù
	testUIAnim1_.emplace(tweeny::from(0.0f, 0)
		.to(0.0f,   255).via(tweeny::easing::linear).during((uint32_t)1000) // Appare
		.to(0.0f,   255).via(tweeny::easing::linear).during((uint32_t)1000) // Aspetta un secondo
		.to(500.0f, 255).via(tweeny::easing::linear).during((uint32_t)2000) // Si muove
		.to(500.0f, 255).via(tweeny::easing::linear).during((uint32_t)1000) // Resta fermo
		.to(500.0f,   0).via(tweeny::easing::linear).during((uint32_t)1000) // Scompare
		.build());


	testUIAnim2_.emplace(tweeny::from(2.0f, 0)
		.to(2.25f, 255).via(tweeny::easing::linear).during((uint32_t)2000) // Appare e si avvicina
		.to(2.5f, 255).via(tweeny::easing::linear).during((uint32_t)2000) // Si avvicina ancora
		.to(2.75f, 0).via(tweeny::easing::linear).during((uint32_t)2000) // Scompare
		.build());


	testUIAnim3_.emplace(tweeny::from(0.0f, 0)
		.to(0.0f, 255).via(tweeny::easing::linear).during((uint32_t)1000) // Stessa cosa del primo, placeholder
		.to(0.0f, 255).via(tweeny::easing::linear).during((uint32_t)1000)
		.to(500.0f, 255).via(tweeny::easing::linear).during((uint32_t)2000)
		.to(500.0f, 255).via(tweeny::easing::linear).during((uint32_t)1000)
		.to(500.0f, 0).via(tweeny::easing::linear).during((uint32_t)1000)
		.build());


	testUIAnim1_->on(tweeny::event::complete, [&](auto& t) {

		
		nothing::LogInfo("Stopped UI Animation 1");
		anim1Active_ = false;
		testUIAnim1_->seek(0);


		while (activeAnimation_ == lastActiveAnimation_)
		{

			activeAnimation_ = nothing::Random::Int32(0, 2);


			nothing::LogInfo("Generating new random");


			if (activeAnimation_ != lastActiveAnimation_)
			{

				lastActiveAnimation_ = activeAnimation_;
				break;

			}
		}


		return tweeny::event::response::ok;


		});


	testUIAnim2_->on(tweeny::event::complete, [&](auto& t) {


		nothing::LogInfo("Stopped UI Animation 2");
		anim2Active_ = false;
		testUIAnim2_->seek(0);


		while (activeAnimation_ == lastActiveAnimation_)
		{

			activeAnimation_ = nothing::Random::Int32(0, 2);


			nothing::LogInfo("Generating new random");


			if (activeAnimation_ != lastActiveAnimation_)
			{

				lastActiveAnimation_ = activeAnimation_;
				break;

			}
		}


		return tweeny::event::response::ok;


		});


	testUIAnim3_->on(tweeny::event::complete, [&](auto& t) {


		nothing::LogInfo("Stopped UI Animation 3");
		anim3Active_ = false;
		testUIAnim3_->seek(0);

		while (activeAnimation_ == lastActiveAnimation_)
		{

			activeAnimation_ = nothing::Random::Int32(0, 2);


			nothing::LogInfo("Generating new random");


			if (activeAnimation_ != lastActiveAnimation_)
			{

				lastActiveAnimation_ = activeAnimation_;
				break;

			}
		}


		return tweeny::event::response::ok;


		});


	activeAnimation_ = nothing::Random::Int32(0, 2);
	lastActiveAnimation_ = activeAnimation_;

}


//=============================================================


void nothing::UserInterface::Update(double deltaTime)
{

	ImGui_ImplOpenGL3_NewFrame();
	ImGui_ImplSDL3_NewFrame();
	ImGui::NewFrame();


	switch (currentContext)
	{

	case UIContext::MainMenu:
		UpdateMainMenuContext(deltaTime);
		break;


	case UIContext::Gameplay:
		UpdateGameContext();
		break;


	case UIContext::SplashScreen:
		UpdateSplashScreenContext();
		break;


	default:
		break;

	}


	if (ImGui::BeginMainMenuBar())
	{

		if (ImGui::BeginMenu("Debug"))
		{

			if (ImGui::MenuItem("UI Debug Values"))       { showUIDebugValues = true; }
			if (ImGui::MenuItem("Render Texture Viewer")) { showRenderTexView = true; }


			ImGui::EndMenu();

		}


		ImGui::EndMainMenuBar();

	}



	// Console di sviluppo
	if (ctx_->inputManager->IsActionTriggered(GameAction::OpenDevConsole)) { showDevConsole = true; }
	ShowDevConsole(ImGui::GetIO().DisplaySize);
	//ImGui::ShowDemoWindow();
	

	ImGui::Render();
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

}


//=============================================================


void nothing::UserInterface::Shutdown()
{

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplSDL3_Shutdown();
	ImGui::DestroyContext();

}


//=============================================================


void nothing::UserInterface::UpdateMainMenuContext(double deltaTime)
{

	ImVec2 scrSz = ImGui::GetIO().DisplaySize;


	ImGuiStyle& style = ImGui::GetStyle();
	style.FontScaleMain = fontScaleBase;


	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));


	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

	
	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImVec2(scrSz.x, scrSz.y));
	ImGui::Begin("MainMenuPanel", nullptr, flags);


	// Logo del gioco
	float logoScaleFac = std::min(scrSz.x / 1920, scrSz.y / 1080);
	ImGui::Image(uiTexture_Logo, ImVec2(900 * logoScaleFac, 700 * logoScaleFac));


	auto& newGameTxt  = ctx_->localManager->GetUIText("uiText_NewGame");
	auto& loadGameTxt = ctx_->localManager->GetUIText("uiText_LoadGame");
	auto& optionsTxt  = ctx_->localManager->GetUIText("uiText_Settings");
	auto& extrasTxt   = ctx_->localManager->GetUIText("uiText_Extras");
	auto& exitGameTxt = ctx_->localManager->GetUIText("uiText_ExitGame");


	buttonSpacingY = 0.0f;
	if (MenuButton(newGameTxt.c_str(),  ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showNewGamePanel = true; }
	buttonSpacingY += buttonHeight + buttonSpacingOffset;
	if (MenuButton(loadGameTxt.c_str(), ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showLoadGamePanel = true; }
	buttonSpacingY += buttonHeight + buttonSpacingOffset;
	if (MenuButton(optionsTxt.c_str(),  ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showOptionsPanel = true;  }
	buttonSpacingY += buttonHeight + buttonSpacingOffset;
	MenuButton(extrasTxt.c_str(),       ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY);
	buttonSpacingY += buttonHeight + buttonSpacingOffset;
	if (MenuButton(exitGameTxt.c_str(), ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { currentEvent = UIEvent::CloseGame; }

	
	ImDrawList* bgDl = ImGui::GetBackgroundDrawList();


	RunUIAnimations(bgDl, scrSz, deltaTime);


	bgDl->AddImage(uiTexture_MenuOverlay, ImVec2(0.0f, 0.0f), ImVec2(scrSz.x, scrSz.y));


	ImGui::End();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor();


	ShowNewGamePanel(scrSz);
	ShowLoadGamePanel(scrSz);
	ShowOptionsPanel(scrSz);


	/*
	ImGui::SetNextWindowSize(ImVec2(320, 260), ImGuiCond_FirstUseEver);
	ImGui::Begin("DebugPanel");

	ImGui::PushItemWidth(90.0f);
	ImGui::DragFloat("Button Width",          &buttonWidth, 1.0f, 1.0f, 600.0f);
	ImGui::DragFloat("Button Height",         &buttonHeight, 1.0f, 1.0f, 600.0f);
	ImGui::DragFloat("Button Offset X",       &buttonOffsetX, 1.0f, 1.0f, 600.0f);
	ImGui::DragFloat("Button Spacing offset", &buttonSpacingOffset, 1.0f, 1.0f, 600.0f);
	ImGui::DragInt  ("Button Tolerance Y",    &toleranceY, 1, 0, 600);
	ImGui::DragFloat("Font Scale Base",       &fontScaleBase, 0.1f, 0.1f, 40.0f);
	ImGui::PopItemWidth();


	if (ImGui::Button("Style TECH"))       { currentStyle = NOTHING_WINSTYLE_TECH;       }
	if (ImGui::Button("Style INDUSTRIAL")) { currentStyle = NOTHING_WINSTYLE_INDUSTRIAL; }
	if (ImGui::Button("Style EVIL"))       { currentStyle = NOTHING_WINSTYLE_EVIL;       }


	ImGui::End();
	*/

}


//=============================================================


void nothing::UserInterface::UpdateGameContext()
{

	ImVec2 scrSz = ImGui::GetIO().DisplaySize;
	auto& uiSharedVals = ctx_->sceneManager->GetCompFromCtx<nothing::components::UISharedValues>();
	auto& uiDbgVals    = ctx_->sceneManager->GetCompFromCtx<nothing::components::UIDebugValues>();


	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));


	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);


	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImVec2(scrSz.x, scrSz.y));


	// Usiamo questi flags perchè altrimenti quelli di default interferiscono
	// con l'interazione dei pulsanti
	ImGuiWindowFlags mainHUDflags =
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoBringToFrontOnFocus |
		ImGuiWindowFlags_NoNavFocus |
		ImGuiWindowFlags_NoBackground |
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing;


	ImGui::Begin("GameHUDPanel", nullptr, mainHUDflags);


	ImDrawList* dl = ImGui::GetForegroundDrawList();
	ImDrawList* bdl = ImGui::GetBackgroundDrawList();


	// Letterbox
	static float letterboxHeight = 90.0f;
	bdl->AddRectFilled(ImVec2(0, -1), ImVec2(scrSz.x, letterboxHeight), IM_COL32(0, 0, 0, 255));
	bdl->AddRectFilled(ImVec2(0, scrSz.y), ImVec2(scrSz.x, scrSz.y - letterboxHeight), IM_COL32(0, 0, 0, 255));


	// Simbolo vita ("+")
	bdl->AddImage(uiTexture_Health, ImVec2(10, scrSz.y - 10), ImVec2(letterboxHeight - 10, (scrSz.y - letterboxHeight) + 10));


	// Barra della vita
	static float x      = 60;
	static float y      = 60;
	static float width  = 520;
	static float height = 10;
	bdl->AddRectFilled(ImVec2(x, scrSz.y - letterboxHeight + y), ImVec2(width, scrSz.y - height), IM_COL32(90, 90, 90, 255));


	ImU32 barColor = IM_COL32(0, 250, 250, 255);


	if (uiSharedVals.healthBarValue < 325.0f)
	{

		barColor = IM_COL32(255, 216, 0, 255);

	}


	if (uiSharedVals.healthBarValue < 200.0f)
	{

		barColor = IM_COL32(255, 0, 0, 255);

	}


	bdl->AddRectFilled(ImVec2(x, scrSz.y - letterboxHeight + y), ImVec2(uiSharedVals.healthBarValue, scrSz.y - height), barColor);
	bdl->AddRectFilled(ImVec2(scrSz.x - 100.0, scrSz.y - 100), ImVec2(scrSz.x - 20.0, scrSz.y - 10), IM_COL32(20, 194, 224, 150));


	// Box di dialogo
	static float dialogueBoxWidth = 750.0f;
	static float dialogueBoxHeight = 240.0f;
	//static float dummyDialogueBoxYOffset = 160.0f; // NOTHING_DBOX_HIGHEST
	static ImVec4 dialogueBoxColor = ImVec4(0.205f, 0.205f, 0.205f, 1.0f);


	// Fade screen
	dl->AddRectFilled(ImVec2(0, 0), scrSz, IM_COL32(0, 0, 0, uiSharedVals.fadeScreenAlpha));


	ImGui::End();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor();


	// Box di dialogo, separato dal contesto HUD effettivo
	// per agevolare e migliorare la visualizzazione
	ImGui::SetNextWindowPos(ImVec2((scrSz.x / 2) - (dialogueBoxWidth / 2), (scrSz.y / 2) + uiSharedVals.dialogueBoxYOffset));
	ImGui::SetNextWindowSize(ImVec2(dialogueBoxWidth, dialogueBoxHeight));


	ImGuiWindowFlags dialogueBoxWindowflags =
		//ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoBringToFrontOnFocus |
		ImGuiWindowFlags_NoNavFocus |
		//ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoInputs |
		ImGuiWindowFlags_NoFocusOnAppearing;


	static ImVec4 borderCol = ImVec4(0.145f, 0.929f, 0.970f, 1.0f);
	static ImVec4 bgCol = ImVec4(0.108f, 0.127f, 0.131f, 0.950f);
	static ImVec4 titleBarColor = ImVec4(0.188f, 0.329f, 0.363f, 0.942f);
	ImGui::PushStyleColor(ImGuiCol_Border, borderCol);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, bgCol);
	ImGui::PushStyleColor(ImGuiCol_TitleBg, titleBarColor);
	ImGui::Begin("Marty###DialogueBoxWindow", (bool*)0, dialogueBoxWindowflags);


	if (!uiSharedVals.dialogueBoxLine.empty())
	{

		ImGui::TextWrapped(uiSharedVals.dialogueBoxLine.c_str());

	}


	ImGui::End();
	ImGui::PopStyleColor(3);


	if (ctx_->inputManager->IsActionTriggered(GameAction::Exit))
	{

		ctx_->windowManager->SetMouseVisible(true);
		ctx_->isGamePaused = true;
		showPauseMenu = true;

	}

	
	if (showPauseMenu)
	{

		float pauseMenuBgAlpha = 0.0f;


		if (!viewMode)
		{

			pauseMenuBgAlpha = 0.7f;

		}


		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, pauseMenuBgAlpha));


		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);


		ImGui::SetNextWindowPos(ImVec2(0, 0));
		ImGui::SetNextWindowSize(ImVec2(scrSz.x, scrSz.y));
		ImGui::Begin("PauseMenuPanel", nullptr, flags);


		float logoScaleFac = std::min(scrSz.x / 1920, scrSz.y / 1080);


		if (!viewMode)
		{
			
			ImGui::Image(uiTexture_Logo, ImVec2(900 * logoScaleFac, 700 * logoScaleFac));

		}


		auto& resumeTxt     = ctx_->localManager->GetUIText("uiText_Resume");
		auto& loadGameTxt   = ctx_->localManager->GetUIText("uiText_LoadGame");
		auto& optionsTxt    = ctx_->localManager->GetUIText("uiText_Settings");
		auto& backToMenuTxt = ctx_->localManager->GetUIText("uiText_BackToMainMenu");


		buttonSpacingY = 0.0f;
		if (MenuButton(resumeTxt.c_str(),     ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showPauseMenu = false; ctx_->windowManager->SetMouseInvisible(); ctx_->isGamePaused = false; }
		buttonSpacingY += buttonHeight + buttonSpacingOffset;
		if (MenuButton(loadGameTxt.c_str(),   ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showLoadGamePanel = true; }
		buttonSpacingY += buttonHeight + buttonSpacingOffset;
		if (MenuButton(optionsTxt.c_str(),    ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showOptionsPanel = true; }
		buttonSpacingY += buttonHeight + buttonSpacingOffset;
		if (MenuButton(backToMenuTxt.c_str(), ImVec2(buttonOffsetX, (scrSz.y / 2.0f) + buttonSpacingY), ImVec2(buttonWidth, buttonHeight), toleranceY)) { showBackToMenuWarning = true; }


		ImGui::End();
		ImGui::PopStyleVar(2);
		ImGui::PopStyleColor();


		ShowLoadGamePanel(scrSz);
		ShowOptionsPanel(scrSz);
		ShowBackToMenuWarning(scrSz);

	}


#pragma region DEBUG VALUES
	

	if (showUIDebugValues)
	{

		ImGui::PushFont(consoleFont);
		ImGui::SetNextWindowPos(ImVec2(30, 90), ImGuiCond_FirstUseEver);
		ImGui::Begin("UI Debug values", &showUIDebugValues);
		ImGui::PushItemWidth(100.0f);
		ImGui::SliderFloat("Player Walk Speed",  &uiDbgVals.playerWalkSpeed, 0.1f, 5.0f);
		ImGui::SliderFloat("Player Run Speed",   &uiDbgVals.playerRunSpeed,  0.1f, 5.0f);
		ImGui::SliderInt("Player Health",        &uiDbgVals.playerHealth,    0,    100);
//      ImGui::SliderFloat("DialogueBoxYOffset", &dialogueBoxYOffset,        0.0f, scrSz.y);
		ImGui::SliderFloat("DialogueBoxWidth",   &dialogueBoxWidth,          1.0f, 1000.0f);
		ImGui::SliderFloat("DialogueBoxHeight",  &dialogueBoxHeight,         1.0f, 1000.0f);
		ImGui::PopItemWidth();


		ImGui::Separator();


		ImGui::ColorEdit4("DBOX BorderCol", &borderCol.x, ImGuiColorEditFlags_Float);
		ImGui::ColorEdit4("DBOX BackgroundCol", &bgCol.x, ImGuiColorEditFlags_Float);
		ImGui::ColorEdit4("DBOX TitleBarCol", &titleBarColor.x, ImGuiColorEditFlags_Float);


		ImGui::Separator();
		ImGui::PushItemWidth(100.0f);
		ImGui::DragFloat("gExposure",                     &uiDbgVals.gExposure,                     0.01f,  0.01f,   1000.0f);
		ImGui::DragFloat("gChromaticAberrationIntensity", &uiDbgVals.gChromaticAberrationIntensity, 0.01f,  0.0f,    1000.0f);
		ImGui::DragFloat("gLightPosX",                    &uiDbgVals.gLightPosX,                    0.1f,  -1000.0f, 1000.0f);
		ImGui::DragFloat("gLightPosY",                    &uiDbgVals.gLightPosY,                    0.1f,  -1000.0f, 1000.0f);
		ImGui::DragFloat("gLightPosZ",                    &uiDbgVals.gLightPosZ,                    0.1f,  -1000.0f, 1000.0f);
		ImGui::DragFloat("gDepthNear",                    &uiDbgVals.gDepthNear,                    0.01f, -1000.0f, 1000.0f);
		ImGui::DragFloat("gDepthFar",                     &uiDbgVals.gDepthFar,                     0.01f, -1000.0f, 1000.0f);
		ImGui::DragFloat("gDepthDimension",               &uiDbgVals.gDepthDimension,               0.01f, -1000.0f, 1000.0f);
		ImGui::PopItemWidth();
		ImGui::End();
		ImGui::PopFont();

	}


	if (showRenderTexView)
	{

		ImGui::SetNextWindowPos(ImVec2(30, 400), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(640, 640), ImGuiCond_FirstUseEver);
		ImGui::Begin("Render texture viewer", &showRenderTexView);


		static bool view = false;


		if (ImGui::Button("Toggle")) { view = !view; }


		ImGui::BeginChild("RenderView");


		if (!view)
		{

			ImGui::Image(ctx_->renderManager->GetRenderTexture(NOTHING_RENDER_TEX_TYPE_DEPTH), ImGui::GetContentRegionAvail(), ImVec2(0, 1), ImVec2(1, 0));

		}
		else
		{

			ImGui::Image(ctx_->renderManager->GetRenderTexture(NOTHING_RENDER_TEX_TYPE_COLOR), ImGui::GetContentRegionAvail(), ImVec2(0, 1), ImVec2(1, 0));

		}


		ImGui::EndChild();


		ImGui::End();

	}
	
	
#pragma endregion

}


//=============================================================


void nothing::UserInterface::UpdateSplashScreenContext()
{

	ImVec2 scrSz = ImGui::GetIO().DisplaySize;


	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));


	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);


	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImVec2(scrSz.x, scrSz.y));


	ImGuiWindowFlags ssFlags =
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoBringToFrontOnFocus |
		ImGuiWindowFlags_NoNavFocus |
		ImGuiWindowFlags_NoBackground |
		ImGuiWindowFlags_NoDecoration |
		ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing;


	ImGui::Begin("SplashScreen", nullptr, ssFlags);


	ImDrawList* dl = ImGui::GetForegroundDrawList();


	float scrCenterX = scrSz.x / 2;
	float scrCenterY = scrSz.y / 2;
	ImVec2 scrCenterPoint = ImVec2(scrCenterX, scrCenterY);


	ImVec2 imgP1 = ImVec2(scrCenterPoint.x - 70, scrCenterPoint.y + 70);
	ImVec2 imgP2 = ImVec2(scrCenterPoint.x + 70, scrCenterPoint.y - 70);

	
	dl->AddImage(uiTexture_NothingLogo, imgP1, imgP2);


	ImGui::End();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor();

}


//=============================================================


void nothing::UserInterface::SwitchContext(UIContext newContext)
{

	currentContext = newContext;

}


//=============================================================


void nothing::UserInterface::ClearEvent()
{

	if (currentEvent != UIEvent::None)
	{

		nothing::LogInfo("Cleared UI event");

	}


	currentEvent = UIEvent::None;

}


//=============================================================


bool nothing::UserInterface::MenuButton(const char* text, ImVec2 pos, ImVec2 size, int textYTolerance)
{

	ImDrawList* draw = ImGui::GetForegroundDrawList();


	ImGui::SetCursorScreenPos(pos);
	ImGui::InvisibleButton(text, size);


	bool hovered = ImGui::IsItemHovered();
	bool clicked = ImGui::IsItemClicked();


	ImU32 col = 0;
	int alpha = 150;
	int hoveredAlpha = 240;


	switch (currentStyle)
	{

		case NOTHING_WINSTYLE_TECH:
			col = hovered ? IM_COL32(0, 245, 245, hoveredAlpha) : IM_COL32(0, 245, 245, alpha);
			break;


		case NOTHING_WINSTYLE_INDUSTRIAL:
			col = hovered ? IM_COL32(240, 240, 240, hoveredAlpha) : IM_COL32(240, 240, 240, alpha);
			break;


		case NOTHING_WINSTYLE_EVIL:
			col = hovered ? IM_COL32(245, 0, 0, hoveredAlpha) : IM_COL32(245, 0, 0, alpha);
			break;


		default:
			col = hovered ? IM_COL32(0, 245, 245, hoveredAlpha) : IM_COL32(0, 245, 245, alpha);
			break;

	}	


	// Rettangolo del bottone
	draw->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), col);


	// Testo del bottone
	draw->AddText(ImVec2(pos.x + 20, pos.y + size.y - (size.y / 2) - textYTolerance), IM_COL32(255, 255, 255, 255), text);


	if (clicked)
	{

		return true;

	}


	return false;

}


//=============================================================


void nothing::UserInterface::CenteredText(const char* text)
{

	auto windowWidth = ImGui::GetWindowSize().x;
	auto textWidth = ImGui::CalcTextSize(text).x;


	ImGui::SetCursorPosX((windowWidth - textWidth) * 0.5f);
	ImGui::Text(text);

}


//=============================================================


// "bool flipVert" serve per flippare verticalmente la texture al caricamento(stbi_set_flip_vertically_on_load(true)).
// Per qualche motivo alcune texture si vedono bene anche se stbi_set_flip_vertically_on_load è FALSO, altre no
uint32_t nothing::UserInterface::CreateUITexture(const char* texturePath, bool flipVert, int32_t filter)
{

	uint32_t res;


	glGenTextures(1, &res);
	glBindTexture(GL_TEXTURE_2D, res);


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);


	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, (GLint)filter);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, (GLint)filter);


	int width, height, nrChannels;
	stbi_set_flip_vertically_on_load(flipVert);


	unsigned char* data = stbi_load(texturePath, &width, &height, &nrChannels, 0);


	if (data)
	{

		switch (nrChannels)
		{

		case 3:
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
			break;


		case 4:
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
			break;


		default:
			nothing::LogError("Unsupported number of channels in UI texture");
			break;

		}


		glGenerateMipmap(GL_TEXTURE_2D);

	}
	else
	{

		nothing::LogError("Failed to load UI texture");

	}


	stbi_image_free(data);


	return res;

}


//=============================================================


void nothing::UserInterface::ShowNewGamePanel(ImVec2& scrSz)
{

	if (showNewGamePanel)
	{

		nothing::UIStyleHelper::AutoPushStyle(currentStyle);


		static ImVec2 newGamePanelPos = ImVec2(0.0f, 0.0f);
		newGamePanelPos.x = (scrSz.x / 2.0f) - (NEW_GAME_PANEL_WIDTH / 2.0f);
		newGamePanelPos.y = (scrSz.y / 2.0f) - (NEW_GAME_PANEL_HEIGHT / 2.0f);


		ImGui::SetNextWindowPos(newGamePanelPos, ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(NEW_GAME_PANEL_WIDTH, NEW_GAME_PANEL_HEIGHT), ImGuiCond_FirstUseEver);


		auto& winTitle = ctx_->localManager->GetUIText("uiText_NewGameTitle");
		ImGui::Begin(winTitle.c_str(), &showNewGamePanel, ImGuiWindowFlags_NoCollapse);


		ImVec2 winSz = ImGui::GetWindowSize();


		CenteredText("Capitolo 1");


		ImGui::Separator();
		CenteredText("Atto I - Lo Ierofante");
		ImGui::Separator();


		if (ImGui::Button("Scena 1 - L'edificio fantasma", ImVec2(winSz.x, 0)))
		{

			ctx_->audioManager->StopMainMenuAmbientSound();
			showNewGamePanel = false;
			showLoadGamePanel = false;
			showOptionsPanel = false;
			currentEvent = UIEvent::BeginGame;

		}
		
		
		//ImGui::Button("Scena 2 - La Città d'Acciaio", ImVec2(winSz.x, 0));
		//ImGui::Button("Scena 3 - Attività illecita", ImVec2(winSz.x, 0));
		//ImGui::Separator();
		//CenteredText("Atto II - Innaugurazione dell'Eroe");
		//ImGui::Separator();
		//ImGui::Button("Scena 1 - In buona compagnia", ImVec2(winSz.x, 0));
		//ImGui::Button("Scena 2 - La fabbrica", ImVec2(winSz.x, 0));
		//ImGui::Button("Scena 3 - La prigione", ImVec2(winSz.x, 0));
		//ImGui::Separator();
		//CenteredText("Atto III - L'ascesa dell'Impero");
		//ImGui::Separator();
		//ImGui::Button("Scena 1 - Nel cuore della cittadella", ImVec2(winSz.x, 0));
		//ImGui::Button("Scena 2 - L'altro mondo", ImVec2(winSz.x, 0));
		//ImGui::Button("Scena 3 - Silenzio radio", ImVec2(winSz.x, 0));


		ImGui::Separator();


		auto& closeBtnTxt = ctx_->localManager->GetUIText("uiText_GenericClose");
		if (ImGui::Button(closeBtnTxt.c_str())) { showNewGamePanel = false; }
		ImGui::End();
		nothing::UIStyleHelper::PopStyle();

	}

}


//=============================================================


void nothing::UserInterface::ShowLoadGamePanel(ImVec2& scrSz)
{

	if (showLoadGamePanel)
	{

		nothing::UIStyleHelper::AutoPushStyle(currentStyle);


		static ImVec2 loadGamePanelPos = ImVec2(0.0f, 0.0f);
		loadGamePanelPos.x = (scrSz.x / 2.0f) - (LOAD_GAME_PANEL_WIDTH / 2.0f);
		loadGamePanelPos.y = (scrSz.y / 2.0f) - (LOAD_GAME_PANEL_HEIGHT / 2.0f);


		ImGui::SetNextWindowPos(loadGamePanelPos, ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(LOAD_GAME_PANEL_WIDTH, LOAD_GAME_PANEL_HEIGHT), ImGuiCond_FirstUseEver);


		auto& winTitle = ctx_->localManager->GetUIText("uiText_LoadGameTitle");
		ImGui::Begin(winTitle.c_str(), &showLoadGamePanel, ImGuiWindowFlags_NoCollapse);


		auto& emptyTxt = ctx_->localManager->GetUIText("uiText_GenericEmpty");


		ImGui::Button("Slot 1");
		ImGui::SameLine();
		ImGui::Text(emptyTxt.c_str());
		ImGui::Button("Slot 2");
		ImGui::SameLine();
		ImGui::Text(emptyTxt.c_str());
		ImGui::Button("Slot 3");
		ImGui::SameLine();
		ImGui::Text(emptyTxt.c_str());
		ImGui::Button("Slot 4");
		ImGui::SameLine();
		ImGui::Text(emptyTxt.c_str());


		ImGui::End();
		nothing::UIStyleHelper::PopStyle();

	}

}


//=============================================================


void nothing::UserInterface::ShowOptionsPanel(ImVec2& scrSz)
{

	if (showOptionsPanel)
	{

		nothing::UIStyleHelper::AutoPushStyle(currentStyle);


		static ImVec2 optionsPanelPos = ImVec2(0.0f, 0.0f);
		optionsPanelPos.x = (scrSz.x / 2.0f) - (OPTIONS_PANEL_WIDTH / 2.0f);
		optionsPanelPos.y = (scrSz.y / 2.0f) - (OPTIONS_PANEL_HEIGHT / 2.0f);


		ImGui::SetNextWindowPos(optionsPanelPos, ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(OPTIONS_PANEL_WIDTH, OPTIONS_PANEL_HEIGHT), ImGuiCond_FirstUseEver);


		auto& winTitle = ctx_->localManager->GetUIText("uiText_SettingsTitle");
		ImGui::Begin(winTitle.c_str(), &showOptionsPanel, ImGuiWindowFlags_NoCollapse);


		// SEZIONE DI GIOCO
		CenteredText("Gioco");
		ImGui::Separator();


		static const char* difficultyItems[] = { "Facile", "Normale", "Difficile" };
		static int currentDifficultyItem = 1;
		ImGui::Combo("Difficoltà", &currentDifficultyItem, difficultyItems, IM_ARRAYSIZE(difficultyItems));


		static bool fastAnimations = false;
		ImGui::Checkbox("Animazioni veloci (?)", &fastAnimations);
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
		{

			ImGui::SetTooltip("Velocizza o rimuove alcune\nanimazioni di gioco o dell'HUD");

		}


		static bool autoRun = false;
		ImGui::Checkbox("Corsa automatica", &autoRun);


		static const char* languageItems[] = { "Italiano", "English" };
		static int currentLanguageItem = 0;
		ImGui::Combo("Lingua", &currentLanguageItem, languageItems, IM_ARRAYSIZE(languageItems));


		// SEZIONE DI GRAFICA
		CenteredText("Grafica - Schermo");
		ImGui::Separator();


		static const char* resolutionItems[] = { "800x600", "1024x768", "1280x720", "1920x1080" };
		static int currentResolutionItem = 3;
		ImGui::Combo("Risoluzione", &currentResolutionItem, resolutionItems, IM_ARRAYSIZE(resolutionItems));


		static const char* fullscreenItems[] = { "Finestra", "Schermo intero", "Senza bordi" };
		static int currentFullscreenItem = 0;
		ImGui::Combo("Modalità schermo", &currentFullscreenItem, fullscreenItems, IM_ARRAYSIZE(fullscreenItems));


		static int brightness = 50;
		ImGui::SliderInt("Luminosità", &brightness, 0, 100);


		static int contrast = 40;
		ImGui::SliderInt("Contrasto", &contrast, 0, 100);


		static bool vsync = true;
		ImGui::Checkbox("Usa V-Sync", &vsync);


		static int textureQuality = 5;
		static int models3DQuality = 5;
		ImGui::SliderInt("Qualità texture", &textureQuality, 1, 5);
		ImGui::SliderInt("Qualità modelli 3D", &models3DQuality, 1, 5);


		// SEZIONE AUDIO
		CenteredText("Audio");
		ImGui::Separator();


		static int masterVolume = 100;
		static int musicVolume = 80;
		static int sfxVolume = 85;
		ImGui::SliderInt("Volume master", &masterVolume, 0, 100);
		ImGui::SliderInt("Volume musica", &musicVolume, 0, 100);
		ImGui::SliderInt("Volume effetti", &sfxVolume, 0, 100);


		static bool muteInBackground = false;
		ImGui::Checkbox("Disattiva audio in background (?)", &muteInBackground);
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
		{

			ImGui::SetTooltip("Disattiva l'audio di gioco quando\nun'altra finestra è in focus");

		}


		static bool useSteamAudio = true;
		ImGui::Checkbox("Usa API Steam Audio (?)", &useSteamAudio);
		if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
		{

			ImGui::SetTooltip("Usa l'API di Steam Audio per\neffetti audio più realistici");

		}


		// SEZIONE CONTROLLI
		CenteredText("Controlli mouse - tastiera");
		ImGui::Separator();


		ImGui::Button("W", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Cammina avanti");


		ImGui::Button("Mouse 1", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Mira");


		ImGui::Button("Mouse 0", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Spara");


		ImGui::Button("Mouse scroll SU'", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Arma precedente");


		ImGui::Button("Mouse scroll GIU'", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Arma successiva");


		ImGui::Button("E", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Usa");


		ImGui::Button("Spazio", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Movimento speciale");


		ImGui::Button("\\", ImVec2(200, 0));
		ImGui::SameLine();
		ImGui::Text("Apri console di sviluppo");


		// SEZIONE ALTRO
		CenteredText("Altro");
		ImGui::Separator();


		static bool useDevConsole = false;
		ImGui::Checkbox("Usa console di sviluppo", &useDevConsole);


		ImGui::Button("Apri cartella di gioco", ImVec2(300, 0));
		ImGui::SameLine();
		ImGui::Button("Apri cartella di salvataggi", ImVec2(340, 0));


		ImGui::Spacing();
		ImGui::Spacing();


		ImGui::Text("Stile dell'interfaccia utente");


		if (ImGui::Button("Stile Tech", ImVec2(300.0f, 0.0f))) { currentStyle = NOTHING_WINSTYLE_TECH; }
		if (ImGui::Button("Stile Industriale", ImVec2(300.0f, 0.0f))) { currentStyle = NOTHING_WINSTYLE_INDUSTRIAL; }
		if (ImGui::Button("Stile Cattivo", ImVec2(300.0f, 0.0f))) { currentStyle = NOTHING_WINSTYLE_EVIL; }


		ImGui::Spacing();
		ImGui::Spacing();
		ImGui::Separator();
		auto& applyTxt = ctx_->localManager->GetUIText("uiText_GenericApply");
		if (ImGui::Button(applyTxt.c_str(), ImVec2(125, 0))) { currentEvent = UIEvent::ApplyOptions; }
		ImGui::SameLine();
		auto& restoreTxt = ctx_->localManager->GetUIText("uiText_GenericRestore");
		if (ImGui::Button(restoreTxt.c_str(), ImVec2(125, 0))) { currentEvent = UIEvent::ResetOptions; }
		

		ImGui::End();
		nothing::UIStyleHelper::PopStyle();

	}

}


//=============================================================


void nothing::UserInterface::ShowBackToMenuWarning(ImVec2& scrSz)
{

	if (showBackToMenuWarning)
	{

		nothing::UIStyleHelper::AutoPushStyle(currentStyle);


		static ImVec2 loadGamePanelPos = ImVec2(0.0f, 0.0f);
		loadGamePanelPos.x = (scrSz.x / 2.0f) - (BACK_TO_MENU_WARNING_WIDTH / 2.0f);
		loadGamePanelPos.y = (scrSz.y / 2.0f) - (BACK_TO_MENU_WARNING_HEIGHT / 2.0f);


		ImGui::SetNextWindowPos(loadGamePanelPos, ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(BACK_TO_MENU_WARNING_WIDTH, BACK_TO_MENU_WARNING_HEIGHT), ImGuiCond_FirstUseEver);


		auto& winTitle = ctx_->localManager->GetUIText("uiText_BackToMainMenuTitle");
		ImGui::Begin(winTitle.c_str(), &showLoadGamePanel, ImGuiWindowFlags_NoCollapse);


		CenteredText("Sei sicuro di voler tornare al menù principale?");
		CenteredText("(I progressi non salvati andranno PERSI!)");


		ImGui::Separator();
		ImGui::Spacing();


		auto& yesBtnText = ctx_->localManager->GetUIText("uiText_GenericYes");
		if (ImGui::Button(yesBtnText.c_str(), ImVec2(50.0f, 0.0f)))
		{

			// Forza ctx_->isGamePaused a FALSO per evitare che resti VERO
			// anche nel contesto del menù
			ctx_->isGamePaused = false;


			// Chiude tutte le finestre della UI
			showNewGamePanel      = false;
			showLoadGamePanel     = false;
			showOptionsPanel      = false;
			showPauseMenu         = false;
			showBackToMenuWarning = false;
			currentEvent          = UIEvent::ReturnToMenu;

		}


		ImGui::SameLine();


		auto& noBtnText = ctx_->localManager->GetUIText("uiText_GenericNo");
		if (ImGui::Button(noBtnText.c_str(), ImVec2(50.0f, 0.0f)))
		{

			showBackToMenuWarning = false;

		}


		ImGui::End();
		nothing::UIStyleHelper::PopStyle();

	}

}


//=============================================================


void nothing::UserInterface::ShowDevConsole(ImVec2& scrSz)
{

	if (showDevConsole)
	{

		ImGui::SetNextWindowPos(ImVec2(scrSz.x - 800 - 50, 150), ImGuiCond_FirstUseEver);
		ImGui::SetNextWindowSize(ImVec2(800, 600), ImGuiCond_FirstUseEver);
		auto& devConsoleTitle = ctx_->localManager->GetUIText("uiText_DevConsole");
		ImGui::Begin(devConsoleTitle.c_str(), &showDevConsole, ImGuiWindowFlags_NoCollapse);


		ImGui::BeginChild("ConsoleLog", ImVec2(0, -ImGui::GetFrameHeightWithSpacing()), true, ImGuiWindowFlags_HorizontalScrollbar);


		if (gConsoleMessages.size() > 40)
		{

			gConsoleMessages.erase(gConsoleMessages.begin());

		}


		for (auto& str : gConsoleMessages)
		{

			ImGui::PushFont(consoleFont);


			if (str.starts_with("[INFO]:"))
			{

				ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), str.c_str());

			}
			else if (str.starts_with("[WARNING]:"))
			{

				ImGui::TextColored(ImVec4(0.941, 0.835, 0.051, 1.0f), str.c_str());

			}
			else if (str.starts_with("[ERROR]:"))
			{

				ImGui::TextColored(ImVec4(1.0, 0.0, 0.0, 1.0f), str.c_str());

			}


			ImGui::PopFont();

		}


		//ImGui::SetScrollHereY(1.0f);


		ImGui::EndChild();


		if (ImGui::InputText("Command line", buf_, IM_ARRAYSIZE(buf_), ImGuiInputTextFlags_EnterReturnsTrue))
		{
			
			if (std::strcmp(buf_, "clear") == 0)
			{

				gConsoleMessages.clear();

			}


			if (std::strcmp(buf_, "test") == 0)
			{

				nothing::LogInfo("Testing...");

			}


			if (std::strcmp(buf_, "totmem") == 0)
			{

				nothing::PrintTotalProgramMemory(true);

			}

		}


		ImGui::End();

	}

}


//=============================================================


void nothing::UserInterface::RunUIAnimations(ImDrawList* _dl, ImVec2& scrSz, double deltaTime)
{

	switch (activeAnimation_)
	{

	case 0:
		anim1Active_ = true;
		break;


	case 1:
		anim2Active_ = true;
		break;


	case 2:
		anim3Active_ = true;
		break;

	}


	if (anim1Active_)
	{

		int32_t step = static_cast<int>(static_cast<float>(deltaTime) * 1000);


		testUIAnim1_->step(step);


		auto [posX, alpha] = testUIAnim1_->peek();

		
		float imgScaleFac = std::min(scrSz.x / 1920, scrSz.y / 1080) * 1.5f;
		_dl->AddImage(uiTexture_MenuAnim1, ImVec2((0.0f - posX) * imgScaleFac, -100.0f * imgScaleFac), ImVec2((1920.0f - posX) * imgScaleFac, 1080.0f * imgScaleFac), ImVec2(0, 1), ImVec2(1, 0), IM_COL32(255, 255, 255, alpha));

	}


	if (anim2Active_)
	{

		int32_t step = static_cast<int>(static_cast<float>(deltaTime) * 1000);


		testUIAnim2_->step(step);


		auto [scaleFac, alpha] = testUIAnim2_->peek();


		glm::vec2 center = 0.0f + glm::vec2(scrSz.x, scrSz.y) * 0.5f;

		float scale = std::min(scrSz.x / 1024.0f, scrSz.y / 1024.0f) * scaleFac;
		glm::vec2 halfSize = glm::vec2(512.0f, 512.0f) * scale;


		_dl->AddImage(
			uiTexture_MenuAnim2,
			ImVec2(center.x - halfSize.x, center.y - halfSize.y),
			ImVec2(center.x + halfSize.x, center.y + halfSize.y),
			ImVec2(0, 1),
			ImVec2(1, 0),
			IM_COL32(255, 255, 255, alpha)
		);

	}


	if (anim3Active_)
	{
		
		int32_t step = static_cast<int>(static_cast<float>(deltaTime) * 1000);


		testUIAnim3_->step(step);


		auto [posX, alpha] = testUIAnim3_->peek();


		float imgScaleFac = std::min(scrSz.x / 1920, scrSz.y / 1080) * 1.5f;
		_dl->AddImage(uiTexture_MenuAnim3, ImVec2((0.0f - posX) * imgScaleFac, -100.0f * imgScaleFac), ImVec2((1920.0f - posX) * imgScaleFac, 1080.0f * imgScaleFac), ImVec2(0, 1), ImVec2(1, 0), IM_COL32(255, 255, 255, alpha));

	}

}


//=============================================================