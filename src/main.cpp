/**
 * @file    main.cpp
 * @author  Jose Miguel Rios Rubio <jrios.github@gmail.com>
 * @date    2025-12-03
 * @version 1.0.0
 * @brief   Application entry point and composition root.
 * @details Creates the functional core and the selected UI frontend, and
 *          connects them. To use another UI framework, replace the frontend
 *          created here (and its CMake target); the core does not change.
 */

/*****************************************************************************/

/* Libraries */

// Standard Libraries
#include <cstdio>
#include <cstring>
#include <iostream>
#include <string>

// Core
#include "application.h"
#include "project_info.h"

// UI
#include "imgui_demo.h"
#include "imgui_user_interface.h"

/*****************************************************************************/

/* Main Function */

int main(int argc, char* argv[])
{
    int return_code = 0;
    bool run_demo = false;

    std::printf("%s\n", project_info.PROJECT_TITLE);

    // Handle Input Arguments
    if (argc > 1)
    {
        std::string arg_run_demo(argv[1]);
        if (arg_run_demo == "--demo")
        {   run_demo = true;   }
    }

    // Run App or Demo
    if (run_demo)
    {
        std::printf("Running Imgui Demo App\n");
        imgui_demo();
    }
    else
    {
        std::printf("Running Imgui User App\n");
        Application application(project_info);
        ImGuiUserInterface ui(application);
        return_code = ui.run();
    }

    return return_code;
}

/*****************************************************************************/
