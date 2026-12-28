/**
 * @file    ui_state.h
 * @brief   Presentation state owned by the Dear ImGui frontend.
 * @details Data that only describes how the UI looks (theme, fonts, window
 *          size, FPS, pop-up requests). It is not part of the functional core,
 *          so another UI framework can define its own presentation state.
 */

#pragma once

/*****************************************************************************/

/* Libraries */

// Standard Libraries
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

// ImGui Libraries
#include "imgui.h"

// Auxiliary Libraries
#include "custom_fonts.h"

/*****************************************************************************/

/* UI State */

/**
 * @brief Presentation state of the Dear ImGui frontend.
 */
struct UiState
{
    /* Data Types */

    /**
     * @brief UI Themes.
     */
    enum class e_theme : uint32_t { DARK, LIGHT, CLASSIC, NUM_THEMES };

    /**
     * @brief Pages reachable from the sidebar navigation.
     */
    enum class e_page : uint32_t { SETTINGS, ABOUT };

    /**
     * @brief Number of UI Themes.
     */
    static constexpr uint32_t NUM_THEMES =
        static_cast<uint32_t>(e_theme::NUM_THEMES);

    /**
     * @brief Font Types.
     */
    enum class e_font_type : uint32_t { H1, H2, H3, TEXT, NUM_FONT_TYPES };

    /**
     * @brief Loaded Font.
     */
    struct Font
    {
        e_font_type type = e_font_type::TEXT;
        const char* name = nullptr;
        s_font_data* bin = nullptr;
        ImFont* imgui = nullptr;
    };

    /***************************/

    /* Constants (layout) */

    static constexpr float footbar_height = 24.0f;
    const ImVec4 color_footbar_bg{0.13f, 0.47f, 0.82f, 1.0f};

    /***************************/

    /* Data */

    int full_window_width = 0;
    int full_window_height = 0;
    int window_width = 0;
    int window_height = 0;
    e_theme theme = e_theme::DARK;
    e_page page = e_page::SETTINGS;
    std::string str_theme = "Undefined";
    std::string footbar_right_text = "Undefined";
    std::vector<Font> fonts;
    std::vector<const char*> font_names;
    int selected_font = 0;
    float fps = 0.0f;

    /* Requests */

    bool exit_request = false;
    bool about_request = false;

    /***************************/

    /**
     * @brief Update the theme name text from the current theme.
     */
    void update_theme_text()
    {
        switch (theme)
        {
            case e_theme::DARK:    str_theme = "Dark";      break;
            case e_theme::LIGHT:   str_theme = "Light";     break;
            case e_theme::CLASSIC: str_theme = "Classic";   break;
            default:               str_theme = "Undefined"; break;
        }
    }
};
