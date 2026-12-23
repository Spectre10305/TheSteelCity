#include "Viewport3DWindow.h"
#include "../IMGUI_Docking/imgui.h"
#include "../IMGUI_Docking/ImGuizmo.h"
#include <glad/glad.h>
#include <stdio.h>
#include <algorithm> // std::min
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>


#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/rotate_vector.hpp>


// =================================================


void nothing_editor::Viewport3DWindow::Init()
{

    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);


    glGenTextures(1, &textureColorBuffer);
    glBindTexture(GL_TEXTURE_2D, textureColorBuffer);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, framebufferWidth, framebufferHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureColorBuffer, 0);


    glGenRenderbuffers(1, &rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, framebufferWidth, framebufferHeight);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo);


    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {

        printf("Can't create framebuffer");

    }


    glBindFramebuffer(GL_FRAMEBUFFER, 0);


    const char* vertexShaderSource = "#version 460 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "layout (location = 1) in vec2 aTexCoord;\n"
        "out vec2 TexCoord;\n"
        "uniform mat4 model;\n"
        "uniform mat4 view;\n"
        "uniform mat4 proj;\n"
        "void main()\n"
        "{\n"
        "   TexCoord = aTexCoord;\n"
        "   gl_Position = proj * view * model * vec4(aPos, 1.0);\n"
        "}\0";


    const char* fragmentShaderSource = "#version 460 core\n"
        "in vec2 TexCoord;\n"
        "out vec4 FragColor;\n"
        "uniform sampler2D tex;\n"
        "void main()\n"
        "{\n"
        "   FragColor = texture(tex, TexCoord);\n"
        "}\n\0";


    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);


    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);


    if (!success)
    {

        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        printf("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n");

    }


    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);


    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);


    if (!success)
    {

        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        printf("ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n");

    }


    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);


    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);


    if (!success)
    {

        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        printf("ERROR::SHADER::PROGRAM::LINKING_FAILED\n");

    }


    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


    glUniform1i(glGetUniformLocation(shaderProgram, "tex"), 0);


    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);


    //testWm = nothing_editor::MakeCubeWorldModel("D:\\TheSteelCity\\assets\\game\\textures\\nothing_logo.png", 2.0f, 2.0f, 2.0f, true);

}


// =================================================


void nothing_editor::Viewport3DWindow::Update3D()
{

    glEnable(GL_DEPTH_TEST);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);


    glViewport(0, 0, static_cast<int>(framebufferWidth), static_cast<int>(framebufferHeight));


    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    glUseProgram(shaderProgram);



    view = glm::mat4(1.0);
    proj = glm::mat4(1.0);


    view = glm::lookAt(camPosition, camPosition + camRotation, camUp);
    proj = glm::perspective(glm::radians(camFOV), winSz.x / winSz.y, camNear, camFar);

    
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"),  1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "proj"),  1, GL_FALSE, glm::value_ptr(proj));


    for (auto& obj : ctx_->currentSceneObjects)
    {


        obj.modelMatrix = glm::mat4(1.0);


        obj.modelMatrix  = glm::translate(obj.modelMatrix, obj.position);
        obj.modelMatrix *= glm::mat4_cast(glm::quat(glm::radians(obj.rotation)));
        //obj.modelMatrix  = glm::scale(obj.modelMatrix, obj.scale);


        glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(obj.modelMatrix));
        nothing_editor::DrawWorldModel(obj.worldModel);

    }


    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glDisable(GL_DEPTH_TEST);

}


// =================================================


void nothing_editor::Viewport3DWindow::Update()
{

	if (enabled)
	{

        static ImGuizmo::OPERATION currentOperation = ImGuizmo::TRANSLATE;
        static ImGuizmo::MODE      currentMode      = ImGuizmo::WORLD;


        ImGui::Begin("Viewport 3D", &enabled, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoBringToFrontOnFocus);


        if (ImGui::BeginMenuBar())
        {

            if (ImGui::BeginMenu("Operation"))
            {

                if (ImGui::MenuItem("Translate")) { currentOperation = ImGuizmo::TRANSLATE; };
                if (ImGui::MenuItem("Rotate"))    { currentOperation = ImGuizmo::ROTATE; };
                if (ImGui::MenuItem("Scale"))     { currentOperation = ImGuizmo::SCALE; };
                

                ImGui::EndMenu();

            }


            ImGui::SetNextItemWidth(50.0f);
            ImGui::DragFloat("##", &snap, 0.05f, 0.05f, 1.0f);
            if (ImGui::IsItemHovered())
            {

                ImGui::SetTooltip("Grid snap value");

            }


            ImGui::Checkbox("Show grid", &showGrid);
            ImGui::Checkbox("Show axis", &showAxis);

            
            ImGui::EndMenuBar();

        }


        ImVec2 winSz_      = ImGui::GetContentRegionAvail();
        ImVec2 viewportPos = ImGui::GetCursorScreenPos();


        winSz.x = winSz_.x;
        winSz.y = winSz_.y;


        ImGui::Image(textureColorBuffer, winSz_, ImVec2(0, 1), ImVec2(1, 0));


        ImGuizmo::SetRect(viewportPos.x, viewportPos.y, winSz.x, winSz.y);
        ImGuizmo::SetDrawlist();

        
        if (showGrid) { ImGuizmo::DrawGrid(glm::value_ptr(view), glm::value_ptr(proj), glm::value_ptr(glm::mat4(1.0)), 200.0f); }
        if (showAxis) { ImGuizmo::DrawAxes(glm::value_ptr(view), glm::value_ptr(proj), glm::value_ptr(glm::mat4(1.0)), 1); }
        

        if (ctx_->selectedObjectIndex != -1)
        {

            auto& currentObj = ctx_->currentSceneObjects.at(ctx_->selectedObjectIndex);
            float snapVal[3] = { snap, snap, snap };


            if (currentOperation == ImGuizmo::ROTATE)
            {

                // Override dello snap per rotazione
                snapVal[0] = 15.0f;
                snapVal[1] = 15.0f;
                snapVal[2] = 15.0f;

            }


            if (ImGuizmo::Manipulate(glm::value_ptr(view), glm::value_ptr(proj), currentOperation, currentMode, glm::value_ptr(currentObj.modelMatrix), (float*)0, snapVal))
            {

                glm::vec3 newPos = glm::vec3(0.0f);
                glm::quat newRot = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
                glm::vec3 newSca = glm::vec3(1.0f);


                glm::vec3 rot = glm::vec3(0.0f);
                ImGuizmo::DecomposeMatrixToComponents(glm::value_ptr(currentObj.modelMatrix), glm::value_ptr(newPos), glm::value_ptr(rot), glm::value_ptr(newSca));


                newRot = glm::quat(glm::radians(rot));


                currentObj.position = newPos;
                currentObj.rotation = glm::degrees(glm::eulerAngles(newRot));


                // Arrotondamento della rotazione per evitare errori della virgola mobile
                currentObj.rotation.x = round(currentObj.rotation.x);
                currentObj.rotation.y = round(currentObj.rotation.y);
                currentObj.rotation.z = round(currentObj.rotation.z);
                //currentObj.scale = newSca;


                ImGuizmo::RecomposeMatrixFromComponents(glm::value_ptr(newPos), glm::value_ptr(rot), glm::value_ptr(newSca), glm::value_ptr(currentObj.modelMatrix));



                if (currentObj.type == nothing_editor::EditorObjectType::Block3D && currentOperation == ImGuizmo::SCALE)
                {

                    float lastScaleValX = currentObj.GetProperty<float>("Width").value();
                    float lastScaleValY = currentObj.GetProperty<float>("Height").value();
                    float lastScaleValZ = currentObj.GetProperty<float>("Depth").value();


                    if (newSca.x > 1.0f)
                    {

                        lastScaleValX += 1.0f;
                        currentObj.SetProperty<float>("Width", lastScaleValX);

                    }


                    if (newSca.y > 1.0f)
                    {

                        lastScaleValY += 1.0f;
                        currentObj.SetProperty<float>("Height", lastScaleValY);

                    }


                    if (newSca.z > 1.0f)
                    {

                        lastScaleValZ += 1.0f;
                        currentObj.SetProperty<float>("Depth", lastScaleValZ);

                    }


                    nothing_editor::UpdateCubeWorldModel(currentObj.worldModel, "dfsf", lastScaleValX, lastScaleValY, lastScaleValZ, false);

                }

            }

        }


        if (ImGui::IsWindowFocused())
        {

#pragma region MOVIMENTO TELECAMERA


            if (ctx_->moveCamForward)
            {

                camPosition += camSpeed * camRotation;

            }


            if (ctx_->moveCamBackward)
            {

                camPosition -= camSpeed * camRotation;

            }


            if (ctx_->moveCamLeft)
            {

                camPosition += camSpeed * -glm::normalize(glm::cross(camRotation, camUp));

            }


            if (ctx_->moveCamRight)
            {

                camPosition += camSpeed * glm::normalize(glm::cross(camRotation, camUp));

            }


            if (ctx_->rotateCamUp)
            {

                camRotation = glm::rotate(camRotation, glm::radians(camSens), glm::normalize(glm::cross(camRotation, camUp)));

            }


            if (ctx_->rotateCamDown)
            {

                camRotation = glm::rotate(camRotation, glm::radians(-camSens), glm::normalize(glm::cross(camRotation, camUp)));

            }


            if (ctx_->rotateCamLeft)
            {

                camRotation = glm::rotate(camRotation, glm::radians(camSens), camUp);

            }


            if (ctx_->rotateCamRight)
            {

                camRotation = glm::rotate(camRotation, glm::radians(-camSens), camUp);

            }


#pragma endregion

        }
        

		ImGui::End();

	}

}


// =================================================