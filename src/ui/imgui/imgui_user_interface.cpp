/**
 * @file    imgui_user_interface.cpp
 * @brief   Dear ImGui frontend implementation file.
 */

/*****************************************************************************/

/* Libraries */

// Class Header
#include "imgui_user_interface.h"

// Auxiliary Libraries
#include "app_events.h"
#include "imgui_backend.h"

/*****************************************************************************/

/* Public Methods */

ImGuiUserInterface::ImGuiUserInterface(Application& app) :
    application{app},
    backend{std::make_unique<IMGUI_BACKEND>()},
    ui{app}
{}

int ImGuiUserInterface::run()
{
    if (!setup())
    {   application.quit();   }

    while (application.is_running())
    {
        handle_events();
        application.update();

        backend->new_frame();
        ui.draw();
        backend->render();
    }

    backend->shutdown();

    return 0;
}

/*****************************************************************************/

/* Private Methods */

bool ImGuiUserInterface::setup()
{
    if (!backend->init(application.project_name()))
    {   return false;   }

    ui.setup();

    return true;
}

void ImGuiUserInterface::handle_events()
{
    backend->poll_events();

    AppEvent event;
    while (backend->pop_event(event))
    {
        if (event.type == AppEventType::QUIT)
        {   application.quit();   }

        // ...
    }
}

/*****************************************************************************/
