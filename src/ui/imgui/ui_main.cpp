/**
 * @file    ui_main.cpp
 * @date    2026-01-01
 * @version 1.1.0
 * @brief   Main UI implementation file.
 * @details This component defines the application main UI to be shown.
 *          Layout: menu bar on top, left sidebar with navigation (Control,
 *          About) and a content area that shows the selected page as cards.
 * @note    Don't mix app logic and UI, any app logic related code shall be
 *          added to the "core" components.
 */

/*****************************************************************************/

/* Libraries */

// Class Header
#include "ui_main.h"

// Auxiliary Libraries
#include "ui_state.h"
#include "project_info.h"

// Standard Libraries
#include <cstdio>
#include <cstring>
#include <string>

// Imgui Libraries
#include "imgui.h"

/*****************************************************************************/

/* Fonts Configuration */

// Note: font names at custom_fonts.h (_fonts array)
static constexpr const char* FONT_INIT = "NK57_Monospace_No_Bk_otf";

static constexpr float FONT_H1_SIZE = 32.0f;
static constexpr float FONT_H2_SIZE = 24.0f;
static constexpr float FONT_H3_SIZE = 18.0f;
static constexpr float FONT_TEXT_SIZE = 15.0f;

/*****************************************************************************/

/* Layout Configuration */

static constexpr float SIDEBAR_WIDTH = 216.0f;
static constexpr float PAGE_PADDING_X = 28.0f;
static constexpr float PAGE_PADDING_Y = 24.0f;
static constexpr float CARD_ROUNDING = 12.0f;
static constexpr float NAV_BUTTON_HEIGHT = 40.0f;

/*****************************************************************************/

/* Theme Palettes */

/**
 * @brief Colors used by one theme.
 */
struct Palette
{
    ImVec4 background;          // Content area background
    ImVec4 sidebar;             // Sidebar and menu bar surface
    ImVec4 card;                // Card surface
    ImVec4 border;              // Subtle 1 px borders and separators
    ImVec4 text;                // Main text
    ImVec4 text_muted;          // Secondary text (labels, hints)
    ImVec4 accent;              // Primary accent
    ImVec4 accent_hovered;
    ImVec4 accent_active;
    ImVec4 accent_soft;         // Translucent accent (active navigation)
    ImVec4 control;             // Neutral buttons and inputs
    ImVec4 control_hovered;
    ImVec4 control_active;
    ImVec4 nav_hovered;         // Inactive navigation button hover
    ImVec4 on_accent;           // Text drawn over the accent color
    ImVec4 status_ready;
    ImVec4 status_connected;
    ImVec4 status_disconnected;
    ImVec4 danger;              // Destructive action (Quit)
    ImVec4 danger_hovered;
    ImVec4 modal_dim;           // Background dimming behind modals
};

/**
 * @brief Build an opaque color from 8-bit RGB components.
 */
static constexpr ImVec4 rgb(int r, int g, int b, float a = 1.0f)
{
    return ImVec4(static_cast<float>(r) / 255.0f, static_cast<float>(g) / 255.0f,
        static_cast<float>(b) / 255.0f, a);
}

// Dark theme (default): slate surfaces with a blue accent.
static constexpr Palette PALETTE_DARK = {
    rgb(0x0F, 0x11, 0x17),
    rgb(0x16, 0x1A, 0x23),
    rgb(0x1E, 0x24, 0x30),
    rgb(0x2A, 0x31, 0x40),
    rgb(0xE6, 0xE9, 0xEF),
    rgb(0x9A, 0xA4, 0xB5),
    rgb(0x3B, 0x82, 0xF6),
    rgb(0x60, 0xA5, 0xFA),
    rgb(0x25, 0x63, 0xEB),
    rgb(0x3B, 0x82, 0xF6, 0.20f),
    rgb(0x27, 0x2E, 0x3C),
    rgb(0x31, 0x3A, 0x4B),
    rgb(0x3A, 0x45, 0x59),
    rgb(0xFF, 0xFF, 0xFF, 0.06f),
    rgb(0xFF, 0xFF, 0xFF),
    rgb(0x60, 0xA5, 0xFA),
    rgb(0x34, 0xD3, 0x99),
    rgb(0xF8, 0x71, 0x71),
    rgb(0xDC, 0x26, 0x26),
    rgb(0xEF, 0x44, 0x44),
    rgb(0x00, 0x00, 0x00, 0.60f),
};

// Light theme: white cards over a light gray background.
static constexpr Palette PALETTE_LIGHT = {
    rgb(0xF4, 0xF6, 0xFA),
    rgb(0xFF, 0xFF, 0xFF),
    rgb(0xFF, 0xFF, 0xFF),
    rgb(0xDF, 0xE3, 0xEB),
    rgb(0x1B, 0x21, 0x30),
    rgb(0x5F, 0x6B, 0x7C),
    rgb(0x25, 0x63, 0xEB),
    rgb(0x3B, 0x82, 0xF6),
    rgb(0x1D, 0x4E, 0xD8),
    rgb(0x25, 0x63, 0xEB, 0.12f),
    rgb(0xEC, 0xEF, 0xF4),
    rgb(0xE1, 0xE6, 0xEE),
    rgb(0xD3, 0xDA, 0xE6),
    rgb(0x0F, 0x17, 0x2A, 0.05f),
    rgb(0xFF, 0xFF, 0xFF),
    rgb(0x25, 0x63, 0xEB),
    rgb(0x05, 0x96, 0x69),
    rgb(0xDC, 0x26, 0x26),
    rgb(0xDC, 0x26, 0x26),
    rgb(0xEF, 0x44, 0x44),
    rgb(0x0F, 0x17, 0x2A, 0.35f),
};

// Classic theme: the traditional Dear ImGui purple, refined.
static constexpr Palette PALETTE_CLASSIC = {
    rgb(0x10, 0x0E, 0x1C),
    rgb(0x19, 0x16, 0x2B),
    rgb(0x22, 0x1E, 0x38),
    rgb(0x3A, 0x33, 0x5C),
    rgb(0xE9, 0xE6, 0xF5),
    rgb(0xA6, 0x9F, 0xC4),
    rgb(0x7C, 0x6B, 0xF2),
    rgb(0x95, 0x86, 0xF7),
    rgb(0x65, 0x54, 0xD9),
    rgb(0x7C, 0x6B, 0xF2, 0.26f),
    rgb(0x2E, 0x29, 0x4A),
    rgb(0x3A, 0x34, 0x5C),
    rgb(0x46, 0x3E, 0x6E),
    rgb(0xFF, 0xFF, 0xFF, 0.06f),
    rgb(0xFF, 0xFF, 0xFF),
    rgb(0xA5, 0x9B, 0xFA),
    rgb(0x4A, 0xDE, 0x80),
    rgb(0xFB, 0x71, 0x85),
    rgb(0xD9, 0x3A, 0x5A),
    rgb(0xEE, 0x4D, 0x6D),
    rgb(0x00, 0x00, 0x00, 0.60f),
};

/**
 * @brief Get the palette of a theme.
 */
static const Palette& palette_for(UiState::e_theme theme)
{
    switch (theme)
    {
        case UiState::e_theme::LIGHT:   return PALETTE_LIGHT;
        case UiState::e_theme::CLASSIC: return PALETTE_CLASSIC;
        case UiState::e_theme::DARK:
        default:                        return PALETTE_DARK;
    }
}

/**
 * @brief Return a copy of a color with a different alpha.
 */
static ImVec4 with_alpha(ImVec4 color, float alpha)
{
    color.w = alpha;
    return color;
}

/*****************************************************************************/

/* Public Methods */

void MainUI::setup()
{
    UiState::Font font_load;

    imgui_io = &(ImGui::GetIO());
    style = &(ImGui::GetStyle());

    // imgui_io->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    // imgui_io->ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    // imgui_io->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    // Default Font setup
    const float default_font_size = 18.0f;
    ImFontConfig font_cfg;
    font_cfg.SizePixels = default_font_size;
    font_cfg.OversampleH = 3;
    font_cfg.OversampleV = 3;
    font_load.name = "Default";
    font_load.type = UiState::e_font_type::TEXT;
    font_load.imgui = imgui_io->Fonts->AddFontDefault();
    imgui_io->FontDefault = font_load.imgui;

    // Load Custom Fonts
    for (std::size_t i = 0U; i < binary_fonts.count(); ++i)
    {
        s_font_data* font = binary_fonts.get(i);
        if (font)
        {
            font_load.bin = font;
            font_load.name = font->name;

            font_load.type = UiState::e_font_type::H1;
            font_load.imgui = add_font(font->data, font->size, FONT_H1_SIZE);
            state.fonts.emplace_back(font_load);

            font_load.type = UiState::e_font_type::H2;
            font_load.imgui = add_font(font->data, font->size, FONT_H2_SIZE);
            state.fonts.emplace_back(font_load);

            font_load.type = UiState::e_font_type::H3;
            font_load.imgui = add_font(font->data, font->size, FONT_H3_SIZE);
            state.fonts.emplace_back(font_load);

            font_load.type = UiState::e_font_type::TEXT;
            font_load.imgui = add_font(font->data, font->size, FONT_TEXT_SIZE);
            state.fonts.emplace_back(font_load);
        }
        else
        {   std::printf("Warning: Fail to load font \"%s\"\n", font->name);   }
    }

    // Create list of fonts names
    state.font_names.reserve(state.fonts.size());
    for (const auto& font : state.fonts)
    {
        bool name_already_added = false;
        for (const char* name : state.font_names)
        {
            if (std::strcmp(name, font.name) == 0)
            {
                name_already_added = true;
                break;
            }
        }

        if (!name_already_added)
        {   state.font_names.push_back(font.name);   }
    }

    // Set initial font to use
    for (size_t i = 0; i < state.font_names.size(); ++i)
    {
        if (std::string(state.font_names[i]) == std::string(FONT_INIT))
        {
            state.selected_font = i;
            break;
        }
    }

    apply_theme();
}

bool MainUI::set_font(const char* name, const UiState::e_font_type type)
{
    bool font_found = false;

    for (const auto& font : state.fonts)
    {
        if (strcmp(font.name, name) != 0)
        {   continue;   }

        if (font.type != type)
        {   continue;   }

        font_found = true;

        ImGui::PushFont(font.imgui);
        return true;
    }

    if (!font_found)
    {   std::printf("Warning: Fail to set font \"%s\"\n", name);   }

    return false;
}

void MainUI::draw()
{
    using e_font_type = UiState::e_font_type;

    // Update presentation data of this frame
    state.update_theme_text();
    state.fps = ImGui::GetIO().Framerate;
    style = &(ImGui::GetStyle());

    // Help > About switches to the About page
    if (state.about_request)
    {
        state.about_request = false;
        state.page = UiState::e_page::ABOUT;
    }

    const bool text_font_pushed = set_font(
        state.font_names[state.selected_font], e_font_type::TEXT);

    // Single full-screen window that hosts the whole UI
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(imgui_io->DisplaySize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("Main", nullptr,
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_MenuBar
    );
    ImGui::PopStyleVar();

    draw_menu_bar();

    // Window sizes (kept for the diagnostics shown on the Control page)
    state.full_window_width = static_cast<int>(imgui_io->DisplaySize.x);
    state.full_window_height = static_cast<int>(imgui_io->DisplaySize.y);
    state.window_width = static_cast<int>(ImGui::GetContentRegionAvail().x);
    state.window_height = static_cast<int>(ImGui::GetContentRegionAvail().y);

    // Middle region (sidebar + page) stops where the footbar begins.
    const float footbar_y = ImGui::GetWindowHeight() - state.footbar_height;
    const float middle_height = footbar_y - ImGui::GetCursorPosY();

    // Left sidebar and content area, side by side
    draw_sidebar(middle_height);
    ImGui::SameLine(0.0f, 0.0f);
    draw_page(middle_height);

    // Full-width footbar, pinned to the bottom edge so it stays visible on
    // every page, below both the sidebar and the page content.
    ImGui::SetCursorPosY(footbar_y);
    draw_footbar();

    draw_exit_popup();

    ImGui::End();
    if (text_font_pushed)
    {   ImGui::PopFont();   }
}

/*****************************************************************************/

/* Private Methods - Setup */

ImFont* MainUI::add_font(const uint8_t* data, const size_t data_len,
    const float size)
{
    void* ptr_data = const_cast<void*>(static_cast<const void*>(data));
    int _data_len = static_cast<int>(data_len);

    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;

    auto& Fonts = imgui_io->Fonts;
    return Fonts->AddFontFromMemoryTTF(ptr_data, _data_len, size, &config);
}

void MainUI::apply_theme()
{
    const Palette& p = palette_for(state.theme);
    ImGuiStyle& s = ImGui::GetStyle();

    // Metrics: generous spacing, rounded corners and subtle borders
    s.WindowPadding = ImVec2(20.0f, 18.0f);
    s.FramePadding = ImVec2(14.0f, 8.0f);
    s.ItemSpacing = ImVec2(10.0f, 10.0f);
    s.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
    s.WindowRounding = 10.0f;
    s.ChildRounding = CARD_ROUNDING;
    s.FrameRounding = 8.0f;
    s.PopupRounding = 12.0f;
    s.GrabRounding = 8.0f;
    s.ScrollbarRounding = 8.0f;
    s.WindowBorderSize = 1.0f;
    s.ChildBorderSize = 1.0f;
    s.PopupBorderSize = 1.0f;
    s.FrameBorderSize = 0.0f;
    s.ScrollbarSize = 12.0f;

    // Colors
    ImVec4* c = s.Colors;
    c[ImGuiCol_Text] = p.text;
    c[ImGuiCol_TextDisabled] = p.text_muted;
    c[ImGuiCol_WindowBg] = p.background;
    c[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_PopupBg] = p.card;
    c[ImGuiCol_Border] = p.border;
    c[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_FrameBg] = p.control;
    c[ImGuiCol_FrameBgHovered] = p.control_hovered;
    c[ImGuiCol_FrameBgActive] = p.control_active;
    c[ImGuiCol_TitleBg] = p.sidebar;
    c[ImGuiCol_TitleBgActive] = p.sidebar;
    c[ImGuiCol_TitleBgCollapsed] = p.sidebar;
    c[ImGuiCol_MenuBarBg] = p.sidebar;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = p.control_hovered;
    c[ImGuiCol_ScrollbarGrabHovered] = p.control_active;
    c[ImGuiCol_ScrollbarGrabActive] = p.accent;
    c[ImGuiCol_CheckMark] = p.accent;
    c[ImGuiCol_SliderGrab] = p.accent;
    c[ImGuiCol_SliderGrabActive] = p.accent_active;
    c[ImGuiCol_Button] = p.control;
    c[ImGuiCol_ButtonHovered] = p.control_hovered;
    c[ImGuiCol_ButtonActive] = p.control_active;
    c[ImGuiCol_Header] = p.accent_soft;
    c[ImGuiCol_HeaderHovered] = p.control_hovered;
    c[ImGuiCol_HeaderActive] = p.control_active;
    c[ImGuiCol_Separator] = p.border;
    c[ImGuiCol_SeparatorHovered] = p.accent;
    c[ImGuiCol_SeparatorActive] = p.accent;
    c[ImGuiCol_TextSelectedBg] = p.accent_soft;
    c[ImGuiCol_NavCursor] = p.accent;
    c[ImGuiCol_ModalWindowDimBg] = p.modal_dim;
}

/*****************************************************************************/

/* Private Methods - Menu Bar */

void MainUI::draw_menu_bar()
{
    if (!ImGui::BeginMenuBar())
    {   return;   }

    if (ImGui::BeginMenu("File"))
    {
        if (ImGui::MenuItem("Exit", "Alt+F4"))
        {   state.exit_request = true;   }
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Help"))
    {
        if (ImGui::MenuItem("About"))
        {   state.about_request = true;   }
        ImGui::EndMenu();
    }

    ImGui::EndMenuBar();
}

/*****************************************************************************/

/* Private Methods - Sidebar */

void MainUI::draw_sidebar(const float height)
{
    const Palette& p = palette_for(state.theme);
    const float sidebar_padding = 14.0f;

    ImGui::PushStyleColor(ImGuiCol_ChildBg, p.sidebar);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
        ImVec2(sidebar_padding, 20.0f));
    ImGui::BeginChild("Sidebar", ImVec2(SIDEBAR_WIDTH, height),
        ImGuiChildFlags_AlwaysUseWindowPadding,
        ImGuiWindowFlags_NoScrollbar);

    const float content_width = ImGui::GetContentRegionAvail().x;

    // Brand header: accent square with the initial, then the project name
    {
        const bool h3_pushed = set_font(
            state.font_names[state.selected_font], UiState::e_font_type::H3);
        const float logo_size = 32.0f;
        const ImVec2 logo_pos = ImGui::GetCursorScreenPos();
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(logo_pos,
            ImVec2(logo_pos.x + logo_size, logo_pos.y + logo_size),
            ImGui::GetColorU32(p.accent), 8.0f);
        const char* initial = "I";
        const ImVec2 initial_size = ImGui::CalcTextSize(initial);
        dl->AddText(ImVec2(
                logo_pos.x + (logo_size - initial_size.x) * 0.5f,
                logo_pos.y + (logo_size - initial_size.y) * 0.5f),
            ImGui::GetColorU32(p.on_accent), initial);
        ImGui::Dummy(ImVec2(logo_size, logo_size));

        ImGui::SameLine(0.0f, 10.0f);
        ImGui::BeginGroup();
        ImGui::TextUnformatted("ImGui C++");
        ImGui::PushStyleColor(ImGuiCol_Text, p.text_muted);
        ImGui::TextUnformatted("Starter");
        ImGui::PopStyleColor();
        ImGui::EndGroup();
        if (h3_pushed)
        {   ImGui::PopFont();   }
    }

    ImGui::Dummy(ImVec2(0.0f, 14.0f));
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.0f, 10.0f));

    // Navigation
    ImGui::PushStyleColor(ImGuiCol_Text, p.text_muted);
    ImGui::TextUnformatted("NAVIGATION");
    ImGui::PopStyleColor();
    ImGui::Dummy(ImVec2(0.0f, 2.0f));
    draw_nav_button("Settings", UiState::e_page::SETTINGS);
    draw_nav_button("About", UiState::e_page::ABOUT);

    // Bottom section: Exit button, version and FPS
    char info[96];
    std::snprintf(info, sizeof(info), "%s  |  %.0f FPS",
        application.project_version(), state.fps);
    const float line_height = ImGui::GetTextLineHeight();
    const float bottom_height = NAV_BUTTON_HEIGHT + 20.0f + line_height;
    const float bottom_y =
        ImGui::GetWindowHeight() - sidebar_padding - bottom_height;
    if (bottom_y > ImGui::GetCursorPosY())
    {   ImGui::SetCursorPosY(bottom_y);   }

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.nav_hovered);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.control);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
    if (ImGui::Button("Exit", ImVec2(content_width, NAV_BUTTON_HEIGHT)))
    {   state.exit_request = true;   }
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(3);

    ImGui::Dummy(ImVec2(0.0f, 0.0f));
    const float info_width = ImGui::CalcTextSize(info).x;
    ImGui::SetCursorPosX(sidebar_padding + (content_width - info_width) * 0.5f);
    ImGui::PushStyleColor(ImGuiCol_Text, p.text_muted);
    ImGui::TextUnformatted(info);
    ImGui::PopStyleColor();

    // Subtle vertical separator between the sidebar and the content
    const ImVec2 sidebar_min = ImGui::GetWindowPos();
    const ImVec2 sidebar_max = ImVec2(sidebar_min.x + SIDEBAR_WIDTH,
        sidebar_min.y + ImGui::GetWindowHeight());
    ImGui::GetWindowDrawList()->AddLine(
        ImVec2(sidebar_max.x - 1.0f, sidebar_min.y),
        ImVec2(sidebar_max.x - 1.0f, sidebar_max.y),
        ImGui::GetColorU32(p.border));

    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

void MainUI::draw_nav_button(const char* label, UiState::e_page page)
{
    const Palette& p = palette_for(state.theme);
    const bool active = (state.page == page);

    if (active)
    {
        ImGui::PushStyleColor(ImGuiCol_Button, p.accent_soft);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.accent_soft);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.accent_soft);
        ImGui::PushStyleColor(ImGuiCol_Text, p.accent_hovered);
    }
    else
    {
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.nav_hovered);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.control);
        ImGui::PushStyleColor(ImGuiCol_Text, p.text);
    }

    // Left-aligned label
    ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.0f, 0.5f));
    const std::string button_label = std::string("    ") + label;
    const bool clicked = ImGui::Button(button_label.c_str(),
        ImVec2(ImGui::GetContentRegionAvail().x, NAV_BUTTON_HEIGHT));
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(4);

    if (clicked)
    {   state.page = page;   }

    // Left accent bar on the active button
    if (active)
    {
        const ImVec2 min = ImGui::GetItemRectMin();
        const ImVec2 max = ImGui::GetItemRectMax();
        const float bar_top = min.y + 10.0f;
        const float bar_bottom = max.y - 10.0f;
        ImGui::GetWindowDrawList()->AddRectFilled(
            ImVec2(min.x + 6.0f, bar_top),
            ImVec2(min.x + 9.0f, bar_bottom),
            ImGui::GetColorU32(p.accent), 1.5f);
    }
}

/*****************************************************************************/

/* Private Methods - Pages */

void MainUI::draw_page(const float height)
{
    const Palette& p = palette_for(state.theme);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, p.background);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding,
        ImVec2(PAGE_PADDING_X, PAGE_PADDING_Y));
    // No scrollbar: pages fit the window, and a spurious scrollbar would
    // otherwise appear next to the rounded content.
    ImGui::BeginChild("Page", ImVec2(0.0f, height),
        ImGuiChildFlags_AlwaysUseWindowPadding,
        ImGuiWindowFlags_NoScrollbar);

    if (state.page == UiState::e_page::ABOUT)
    {   draw_about_page();   }
    else
    {   draw_settings_page();   }

    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}



/**
 * @brief Begin a rounded card. Must be closed with end_card().
 * @param id Unique card identifier.
 * @param p Current palette.
 */
static void begin_card(const char* id, const Palette& p)
{
    ImGui::PushStyleColor(ImGuiCol_ChildBg, p.card);
    ImGui::PushStyleColor(ImGuiCol_Border, p.border);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(22.0f, 20.0f));
    ImGui::BeginChild(id, ImVec2(0.0f, 0.0f),
        ImGuiChildFlags_Borders |
        ImGuiChildFlags_AutoResizeY |
        ImGuiChildFlags_AlwaysUseWindowPadding);
}

/**
 * @brief End a card started with begin_card().
 */
static void end_card()
{
    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor(2);
}

/**
 * @brief Draw a card section title.
 */
static void draw_card_title(const char* title, const Palette& p)
{
    ImGui::TextUnformatted(title);
    ImGui::PushStyleColor(ImGuiCol_Separator, p.border);
    ImGui::Separator();
    ImGui::PopStyleColor();
    ImGui::Dummy(ImVec2(0.0f, 4.0f));
}

/**
 * @brief Draw a pill badge with a colored dot and the status text.
 */
static void draw_status_badge(const std::string& status, const Palette& p)
{
    ImVec4 color = p.status_ready;
    if (status == "Connected")
    {   color = p.status_connected;   }
    else if (status == "Disconnected")
    {   color = p.status_disconnected;   }

    const float pad_x = 12.0f;
    const float pad_y = 6.0f;
    const float dot_radius = 4.0f;
    const float dot_gap = 8.0f;
    const ImVec2 text_size = ImGui::CalcTextSize(status.c_str());
    const ImVec2 size(
        pad_x + dot_radius * 2.0f + dot_gap + text_size.x + pad_x,
        text_size.y + pad_y * 2.0f);

    const ImVec2 pos = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
        ImGui::GetColorU32(with_alpha(color, 0.16f)), size.y * 0.5f);
    dl->AddCircleFilled(
        ImVec2(pos.x + pad_x + dot_radius, pos.y + size.y * 0.5f),
        dot_radius, ImGui::GetColorU32(color));
    dl->AddText(
        ImVec2(pos.x + pad_x + dot_radius * 2.0f + dot_gap, pos.y + pad_y),
        ImGui::GetColorU32(color), status.c_str());

    ImGui::Dummy(size);
}

/**
 * @brief Draw a muted field label.
 */
static void draw_label(const char* text, const Palette& p)
{
    ImGui::PushStyleColor(ImGuiCol_Text, p.text_muted);
    ImGui::TextUnformatted(text);
    ImGui::PopStyleColor();
}

void MainUI::draw_settings_page()
{
    const Palette& p = palette_for(state.theme);
    const char* font_name = state.font_names[state.selected_font];

    // Page header
    const bool h2_pushed = set_font(font_name, UiState::e_font_type::H2);
    ImGui::TextUnformatted("Settings");
    if (h2_pushed)
    {   ImGui::PopFont();   }
    draw_label("Application Settings", p);
    ImGui::Dummy(ImVec2(0.0f, 8.0f));

    // Card: Appearance & Diagnostics
    begin_card("AppearanceCard", p);
    {
        const bool h3_pushed = set_font(font_name, UiState::e_font_type::H3);
        draw_card_title("Appearance & Diagnostics", p);
        if (h3_pushed)
        {   ImGui::PopFont();   }

        const float label_width = 130.0f;

        // Theme switcher: one segment per theme
        draw_label("Theme", p);
        ImGui::SameLine(label_width);
        {
            struct ThemeOption { const char* label; UiState::e_theme theme; };
            static constexpr ThemeOption options[] = {
                {"Dark", UiState::e_theme::DARK},
                {"Light", UiState::e_theme::LIGHT},
                {"Classic", UiState::e_theme::CLASSIC},
            };
            ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(4.0f, 10.0f));
            for (std::size_t i = 0; i < 3; ++i)
            {
                if (i > 0)
                {   ImGui::SameLine();   }
                const bool selected = (state.theme == options[i].theme);
                if (selected)
                {
                    ImGui::PushStyleColor(ImGuiCol_Button, p.accent);
                    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                        p.accent_hovered);
                    ImGui::PushStyleColor(ImGuiCol_ButtonActive,
                        p.accent_active);
                    ImGui::PushStyleColor(ImGuiCol_Text, p.on_accent);
                }
                if (ImGui::Button(options[i].label, ImVec2(92.0f, 0.0f)))
                {
                    state.theme = options[i].theme;
                    apply_theme();
                }
                if (selected)
                {   ImGui::PopStyleColor(4);   }
            }
            ImGui::PopStyleVar();
        }

        // Font selector
        draw_label("Font", p);
        ImGui::SameLine(label_width);
        ImGui::SetNextItemWidth(280.0f);
        int new_selection = state.selected_font;
        ImGui::Combo("##font", &new_selection, state.font_names.data(),
            static_cast<int>(state.font_names.size()));
        if (new_selection != state.selected_font)
        {   state.selected_font = new_selection;   }

        ImGui::Dummy(ImVec2(0.0f, 2.0f));
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.0f, 2.0f));

        // Diagnostics
        draw_label("Window size", p);
        ImGui::SameLine(label_width);
        ImGui::Text("%d x %d", state.full_window_width,
            state.full_window_height);

        draw_label("Frame rate", p);
        ImGui::SameLine(label_width);
        ImGui::Text("%.1f FPS", state.fps);
    }
    end_card();
}

void MainUI::draw_about_page()
{
    const Palette& p = palette_for(state.theme);
    const char* font_name = state.font_names[state.selected_font];

    // Page header
    const bool h2_pushed = set_font(font_name, UiState::e_font_type::H2);
    ImGui::TextUnformatted("About");
    if (h2_pushed)
    {   ImGui::PopFont();   }
    draw_label("Project information and architecture.", p);
    ImGui::Dummy(ImVec2(0.0f, 8.0f));

    begin_card("AboutCard", p);
    {
        const bool h3_pushed = set_font(font_name, UiState::e_font_type::H3);
        draw_card_title("Project", p);
        if (h3_pushed)
        {   ImGui::PopFont();   }

        const float label_width = 130.0f;
        struct Row { const char* label; std::string value; };
        const Row rows[] = {
            {"Name", project_info.PROJECT_NAME},
            {"Version", project_info.PROJECT_VERSION},
            {"Build type", project_info.BUILD_TYPE},
            {"Build date", project_info.BUILD_DATE},
            {"Build time", project_info.BUILD_TIME},
        };
        for (const Row& row : rows)
        {
            draw_label(row.label, p);
            ImGui::SameLine(label_width);
            ImGui::TextUnformatted(row.value.c_str());
        }

        ImGui::Dummy(ImVec2(0.0f, 2.0f));
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.0f, 2.0f));

        const bool h3b_pushed = set_font(font_name, UiState::e_font_type::H3);
        ImGui::TextUnformatted("Architecture");
        if (h3b_pushed)
        {   ImGui::PopFont();   }
        ImGui::PushStyleColor(ImGuiCol_Text, p.text_muted);
        ImGui::TextWrapped(
            "The functional core (src/core) is fully decoupled from the user "
            "interface. This Dear ImGui frontend reads the core state and "
            "calls its actions, so the UI framework can be replaced without "
            "changing the core.");
        ImGui::PopStyleColor();
    }
    end_card();
}

/*****************************************************************************/

/* Private Methods - Draw Footbar */

void MainUI::draw_footbar()
{
    ImGui::PushStyleColor(ImGuiCol_ChildBg, state.color_footbar_bg);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
    ImGui::BeginChild("footbar",
        ImVec2(0, state.footbar_height),
        false,
        ImGuiWindowFlags_NoScrollbar);

    float pad = 10.0f;
    float y = ImGui::GetCursorPosY() + 2.5f;
    float w = ImGui::GetWindowWidth();

    // Text: Status
    ImGui::SetCursorPos(ImVec2(pad, y));
    ImGui::Text("Status: %s", application.status().c_str());

    // Text: Project Info
    state.footbar_right_text =
        std::string(application.project_version());
    bool show_fps = false;
    if (show_fps)
    {
        char fps[32];
        snprintf(fps, sizeof(fps), "FPS: %.1f", state.fps);
        state.footbar_right_text = state.footbar_right_text + " | " + fps;
    }
    const char* text = state.footbar_right_text.c_str();
    float text_w = ImGui::CalcTextSize(text).x;
    ImGui::SetCursorPos(ImVec2(w - text_w - pad, y));
    ImGui::Text("%s", text);

    ImGui::EndChild();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

/*****************************************************************************/

/* Private Methods - Exit Pop-Up */

void MainUI::draw_exit_popup()
{
    using e_font_type = UiState::e_font_type;
    const Palette& p = palette_for(state.theme);
    ImGuiIO& io = *imgui_io;

    if (state.exit_request)
    {
        state.exit_request = false;
        ImGui::OpenPopup("Quit App?");
    }

    // Center the pop-up
    ImGui::SetNextWindowPos(
        ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f),
        ImGuiCond_Always,
        ImVec2(0.5f, 0.5f)
    );

    const ImVec2 popup_size(460.0f, 0.0f);
    ImGui::SetNextWindowSize(popup_size, ImGuiCond_Always);

    ImGuiWindowFlags flags =
        ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings |
        ImGuiWindowFlags_AlwaysAutoResize;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(28.0f, 24.0f));
    if (ImGui::BeginPopupModal("Quit App?", nullptr, flags))
    {
        const float content_width = ImGui::GetContentRegionAvail().x;

        // Title
        const bool heading_font_pushed = set_font(
            state.font_names[state.selected_font], e_font_type::H2);
        const char* title = "Quit App?";
        float text_width = ImGui::CalcTextSize(title).x;
        ImGui::SetCursorPosX(
            ImGui::GetCursorPosX() + (content_width - text_width) * 0.5f);
        ImGui::TextUnformatted(title);
        if (heading_font_pushed)
        {   ImGui::PopFont();   }

        // Message
        const char* message = "Are you sure you want to close the application?";
        text_width = ImGui::CalcTextSize(message).x;
        ImGui::PushStyleColor(ImGuiCol_Text, p.text_muted);
        if (text_width < content_width)
        {
            ImGui::SetCursorPosX(
                ImGui::GetCursorPosX() + (content_width - text_width) * 0.5f);
            ImGui::TextUnformatted(message);
        }
        else
        {   ImGui::TextWrapped("%s", message);   }
        ImGui::PopStyleColor();

        // Buttons: Cancel and Quit
        const ImVec2 button_size(130.0f, 38.0f);
        const float spacing = 12.0f;
        const float total = button_size.x * 2.0f + spacing;
        ImGui::Dummy(ImVec2(0.0f, 10.0f));
        ImGui::SetCursorPosX(
            ImGui::GetCursorPosX() + (content_width - total) * 0.5f);
        if (ImGui::Button("Cancel", button_size))
        {   ImGui::CloseCurrentPopup();   }

        ImGui::SameLine(0.0f, spacing);
        ImGui::PushStyleColor(ImGuiCol_Button, p.danger);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, p.danger_hovered);
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, p.danger);
        ImGui::PushStyleColor(ImGuiCol_Text, p.on_accent);
        if (ImGui::Button("Quit", button_size))
        {
            application.quit();
            ImGui::CloseCurrentPopup();
        }
        ImGui::PopStyleColor(4);

        ImGui::EndPopup();
    }
    ImGui::PopStyleVar();
}

/*****************************************************************************/
