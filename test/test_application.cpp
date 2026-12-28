/**
 * @file    test_application.cpp
 * @brief   Unit tests for the application functional core.
 * @details These tests link only the core library, so they build and run
 *          without any UI, windowing or graphics library.
 */

/*****************************************************************************/

/* Libraries */

// Standard Libraries
#include <iostream>
#include <string>

// Core
#include "application.h"
#include "project_info.h"

/*****************************************************************************/

/* Test Helpers */

static int failures = 0;
static int checks = 0;

static void check(const bool condition, const char* expression, const int line)
{
    ++checks;
    if (!condition)
    {
        ++failures;
        std::cerr << "FAILED (line " << line << "): " << expression << "\n";
    }
}

#define CHECK(condition) check((condition), #condition, __LINE__)

/*****************************************************************************/

/* Tests */

static void test_initial_state()
{
    Application app(project_info);

    CHECK(app.is_running());
    CHECK(app.status() == "Ready");
    CHECK(std::string(app.project_name()) == project_info.PROJECT_NAME);
    CHECK(std::string(app.project_version()) == project_info.PROJECT_VERSION);
}

static void test_connect_is_applied_on_update()
{
    Application app(project_info);

    app.request_connect();
    CHECK(app.status() == "Ready");

    app.update();
    CHECK(app.status() == "Connected");

    // The request is consumed, later updates keep the status
    app.update();
    CHECK(app.status() == "Connected");
}

static void test_disconnect_is_applied_on_update()
{
    Application app(project_info);

    app.request_connect();
    app.update();
    app.request_disconnect();
    app.update();
    CHECK(app.status() == "Disconnected");
}

static void test_disconnect_wins_when_both_are_requested()
{
    Application app(project_info);

    app.request_connect();
    app.request_disconnect();
    app.update();
    CHECK(app.status() == "Disconnected");
}

static void test_quit_stops_the_application()
{
    Application app(project_info);

    app.quit();
    CHECK(!app.is_running());
}

/*****************************************************************************/

/* Main Function */

int main()
{
    test_initial_state();
    test_connect_is_applied_on_update();
    test_disconnect_is_applied_on_update();
    test_disconnect_wins_when_both_are_requested();
    test_quit_stops_the_application();

    if (failures == 0)
    {
        std::cout << "All " << checks << " checks passed\n";
        return 0;
    }

    std::cerr << failures << " of " << checks << " checks failed\n";
    return 1;
}
