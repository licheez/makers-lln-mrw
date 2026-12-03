#pragma once

#include "SeverityEnu.h"

namespace makerslln
{
    namespace mrw
    {
        /// @brief Represents a method result notification.
        /// @details Associates a severity level with
        /// a descriptive message.
        class MethodResultNotification
        {
        public:
            /// @brief Creates an empty notification.
            MethodResultNotification()
                : _severity(SeverityEnu::Ok),
                  _message("")
            {
            }

            /// @brief Creates a notification.
            /// @param severity The notification severity.
            /// @param message The notification message.
            /// @note The message must remain valid
            /// throughout the notification lifetime.
            MethodResultNotification(
                SeverityEnu severity,
                const char* message)
                : _severity(severity),
                  _message(message ? message : "")
            {
            }

            /// @brief Returns the notification severity.
            /// @return The severity level.
            SeverityEnu severity() const
            {
                return _severity;
            }

            /// @brief Returns the notification message.
            /// @return The notification message.
            const char* message() const
            {
                return _message;
            }

        private:
            /// @brief The notification severity.
            SeverityEnu _severity;

            /// @brief The notification message.
            const char* _message;
        };
    }
}