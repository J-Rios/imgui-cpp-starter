/**
 * @file    user_interface.h
 * @brief   Interface implemented by every UI frontend.
 * @details A UI frontend owns the window, the event loop and the drawing.
 *          It reads the core state and calls core actions. The core does not
 *          know this interface.
 */

#pragma once

/*****************************************************************************/

/* User Interface */

/**
 * @brief UI frontend interface.
 */
struct UserInterface
{
    /**
     * @brief Run the UI until the application finishes.
     * @return int Execution return code.
     */
    virtual int run() = 0;

    virtual ~UserInterface() = default;
};
