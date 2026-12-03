#pragma once

#include "MethodResultNotification.h"

namespace makerslln
{
    namespace mrw
    {
        /// @brief Provides common method result functionality.
        /// @details Manages notifications and determines
        /// the outcome of an operation from their severity.
        class MethodResultBase
        {
        public:
            /// @brief Maximum number of stored notifications.
            static constexpr uint8_t MaxNotifications = 4;

            /// @brief Creates an empty successful result.
            MethodResultBase() = default;

            /// @brief Determines whether the operation succeeded.
            /// @return True if no failure has been reported.
            bool success() const
            {
                return !failure();
            }

            /// @brief Determines whether the operation failed.
            /// @return True if an error or fatal notification exists.
            bool failure() const
            {
                return isFailure(severity());
            }

            /// @brief Returns the highest notification severity.
            /// @return The highest severity, or Ok if empty.
            SeverityEnu severity() const
            {
                auto highest = SeverityEnu::Ok;

                for (uint8_t i = 0; i < _notificationCount; ++i)
                {
                    if (_notifications[i].severity() > highest)
                    {
                        highest = _notifications[i].severity();
                    }
                }

                return highest;
            }

            /// @brief Returns the stored notification count.
            /// @return The number of stored notifications.
            uint8_t notificationCount() const
            {
                return _notificationCount;
            }

            /// @brief Returns the stored notifications.
            /// @return A read-only pointer to the notification array.
            /// @note Use notificationCount() to determine its size.
            const MethodResultNotification* notifications() const
            {
                return _notifications;
            }

            /// @brief Indicates whether notifications were lost
            /// because the storage capacity was exceeded.
            /// @return True if the capacity was exceeded.
            bool hasOverflow() const
            {
                return _hasOverflow;
            }

            /// @brief Adds a notification to the result.
            /// @param notification The notification to add.
            /// @return True if the notification was stored.
            /// @details When capacity is exceeded, a more severe
            /// notification replaces a less severe one.
            bool addNotification(
                const MethodResultNotification& notification)
            {
                if (_notificationCount < MaxNotifications)
                {
                    _notifications[_notificationCount++] =
                        notification;

                    return true;
                }

                _hasOverflow = true;

                uint8_t lowestIndex = 0;

                for (uint8_t i = 1; i < MaxNotifications; ++i)
                {
                    if (_notifications[i].severity() <
                        _notifications[lowestIndex].severity())
                    {
                        lowestIndex = i;
                    }
                }

                if (notification.severity() >
                    _notifications[lowestIndex].severity())
                {
                    _notifications[lowestIndex] = notification;
                    return true;
                }

                return false;
            }

            /// @brief Adds a notification to the result.
            /// @param severity The notification severity.
            /// @param message The notification message.
            /// @return True if the notification was stored.
            /// @note The message must outlive the result.
            bool addNotification(
                SeverityEnu severity,
                const char* message)
            {
                return addNotification(
                    MethodResultNotification(severity, message));
            }

        private:
            /// @brief Fixed-capacity notification storage.
            MethodResultNotification
                _notifications[MaxNotifications];

            /// @brief Number of stored notifications.
            uint8_t _notificationCount = 0;

            /// @brief Indicates notification storage overflow.
            bool _hasOverflow = false;
        };
    }
}