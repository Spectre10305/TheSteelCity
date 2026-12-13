#include "MapToolsWindow.h"
#include "../IMGUI_Docking/imgui.h"
#include <string>


// =================================================


void nothing_editor::MapToolsWindow::Update()
{

    static float btnSz = 60.0f;
    ImGui::Begin("Tools");


    if (ImGui::Button("Cube", ImVec2(btnSz, btnSz))) { CreateNewCube(); };
    if(ImGui::Button("Plane", ImVec2(btnSz, btnSz))) {};
    if(ImGui::Button("Prop",  ImVec2(btnSz, btnSz))) {};


    ImGui::End();

}


// =================================================


void nothing_editor::MapToolsWindow::CreateNewCube()
{

    auto objID = ctx_->currentSceneObjects.size();


    nothing_editor::EditorObject cube;
    cube.ID                        = objID;
    cube.name                      = "Cube" + std::to_string(objID);
    cube.position                  = glm::vec3(0.0f, 0.0f, 0.0f);
    cube.rotation                  = glm::vec3(0.0f, 0.0f, 0.0f);
    cube.properties["Width"]       = 1.0f;
    cube.properties["Height"]      = 1.0f;
    cube.properties["Depth"]       = 1.0f;
    cube.properties["TextureName"] = "tex_nothing_logo.png";


    ctx_->currentSceneObjects.emplace_back(cube);


    // Simula il testo del bottone dell'inspector
    std::string msg = "Created new Cube: " + cube.name + "##" + std::to_string(cube.ID);
    printf("New Object created: %s\n", msg.c_str());

}


// =================================================