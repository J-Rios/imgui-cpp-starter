/**
 * @file    ui_main.h
 * @brief   Main UI class definition file.
 * @details This component defines the application main UI to be shown with
 *          Dear ImGui. It reads the functional core state and calls core
 *          actions; the core does not know about this class.
 */

#pragma once

/*****************************************************************************/

/* Libraries */

// ImGui Libraries
#include "imgui.h"

// Auxiliary Libraries
#include "application.h"
#include "ui_state.h"

/*****************************************************************************/

/* UI Class Definition */

/**
 * @brief Main UI to draw.
 */
class MainUI
{
    public:

    /**
     * @brief Construct the main UI.
     * @param app Application functional core.
     */
    explicit MainUI(Application& app) :
        application{app} {}

    /**
     * @brief Setup the main UI.
     */
    void setup();

    /**
     * @brief Draw the main UI.
     */
    void draw();

    /*************************************************************************/

    /* Private Attributes */

    private:

    /**
     * @brief Reference to the Application functional core.
     */
    Application& application;

    /**
     * @brief Presentation state of this UI.
     */
    UiState state;

    /**
     * @brief Dear ImGui IO and style pointers.
     */
    ImGuiIO* imgui_io = nullptr;
    ImGuiStyle* style = nullptr;

    /*************************************************************************/

    /* Private Methods */

    /**
     * @brief Add a Font to be used by the Application.
     * @param data Font data.
     * @param data_len Number of bytes of font data.
     * @param size Font text size.
     */
    ImFont* add_font(const uint8_t* data, const size_t data_len,
        const float size);

    /**
     * @brief Set the current font to be used.
     * @param name Font name.
     * @param type Font type.
     * @return true Font set successfully.
     * @return false Font not found.
     */
    bool set_font(const char* name, const UiState::e_font_type type);

    /**
     * @brief Draw Main UI Content region.
     */
    void draw_content();

    /**
     * @brief Draw Main UI Footbar.
     */
    void draw_footbar();

    /**
     * @brief Draw the exit pop-up window.
     */
    void draw_exit_popup();

    /**
     * @brief Change UI Theme.
     */
    void change_theme();
};

/*****************************************************************************/
