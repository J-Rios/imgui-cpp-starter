/**
 * @file    application.h
 * @brief   Functional core of the application.
 * @details Owns the application state and exposes the actions that can change
 *          it. This component is independent of any UI framework: a UI (Dear
 *          ImGui, Qt, a CLI, a web frontend, ...) reads the state and calls
 *          these actions, but the core never calls or includes UI code.
 */

#pragma once

/*****************************************************************************/

/* Libraries */

// Standard Libraries
#include <string>

// Auxiliary Libraries
#include "project_info.h"

/*****************************************************************************/

/* Application */

/**
 * @brief Application functional core.
 */
class Application
{
    public:

    /**
     * @brief Construct the application core.
     * @param project_information Project information from the build system.
     */
    explicit Application(const s_project_info& project_information);

    /*************************************************************************/

    /* Actions */

    /**
     * @brief Request a connection. Applied on the next update().
     */
    void request_connect();

    /**
     * @brief Request a disconnection. Applied on the next update().
     */
    void request_disconnect();

    /**
     * @brief Stop the application.
     */
    void quit();

    /**
     * @brief Advance the application logic by one step.
     * @details Applies the pending requests. A UI calls this once per frame
     *          (or once per received command).
     */
    void update();

    /*************************************************************************/

    /* State Queries */

    /**
     * @brief Check if the application is still running.
     */
    bool is_running() const;

    /**
     * @brief Get the current connection status text.
     */
    const std::string& status() const;

    /**
     * @brief Get the project name.
     */
    const char* project_name() const;

    /**
     * @brief Get the project version string.
     */
    const char* project_version() const;

    /*************************************************************************/

    private:

    const s_project_info& info;
    bool running = true;
    bool connect_requested = false;
    bool disconnect_requested = false;
    std::string current_status = "Ready";
};
