/**
 * @file    application.cpp
 * @brief   Functional core of the application implementation.
 */

/*****************************************************************************/

/* Libraries */

// Class Header
#include "application.h"

/*****************************************************************************/

/* Public Methods */

Application::Application(const s_project_info& project_information) :
    info{project_information}
{}

void Application::request_connect()
{
    connect_requested = true;
}

void Application::request_disconnect()
{
    disconnect_requested = true;
}

void Application::quit()
{
    running = false;
}

void Application::update()
{
    if (connect_requested)
    {
        current_status = "Connected";
        connect_requested = false;
    }

    if (disconnect_requested)
    {
        current_status = "Disconnected";
        disconnect_requested = false;
    }
}

bool Application::is_running() const
{
    return running;
}

const std::string& Application::status() const
{
    return current_status;
}

const char* Application::project_name() const
{
    return info.PROJECT_NAME;
}

const char* Application::project_version() const
{
    return info.PROJECT_VERSION;
}
