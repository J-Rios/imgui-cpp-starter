/**
 * @file    imgui_user_interface.h
 * @brief   Dear ImGui frontend definition file.
 * @details UI adapter that runs the application with Dear ImGui on top of the
 *          SDL or GLFW backend. It drives the frame loop, translates window
 *          events into core actions and draws the UI from the core state.
 */

#pragma once

/*****************************************************************************/

/* Libraries */

// Standard Libraries
#include <memory>

// Auxiliary Libraries
#include "application.h"
#include "backend_interface.h"
#include "ui_main.h"
#include "user_interface.h"

/*****************************************************************************/

/* Dear ImGui User Interface */

/**
 * @brief Dear ImGui implementation of the UI frontend.
 */
class ImGuiUserInterface : public UserInterface
{
    public:

    /**
     * @brief Construct the Dear ImGui frontend.
     * @param app Application functional core.
     */
    explicit ImGuiUserInterface(Application& app);

    /**
     * @brief Run the UI until the application finishes.
     * @return int Execution return code.
     */
    int run() override;

    /*************************************************************************/

    private:

    /**
     * @brief Application functional core.
     */
    Application& application;

    /**
     * @brief Window and rendering backend (SDL or GLFW, selected at build).
     */
    std::unique_ptr<IBackend> backend;

    /**
     * @brief Main UI drawn every frame.
     */
    MainUI ui;

    /**
     * @brief Initialize the backend and the UI.
     * @return true Setup success.
     * @return false Setup fail.
     */
    bool setup();

    /**
     * @brief Poll window events and forward them to the core as actions.
     */
    void handle_events();
};

/*****************************************************************************/
