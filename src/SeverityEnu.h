#pragma once

#include <stdint.h>

namespace makerslln
{
    namespace mrw
    {
        /// @brief Defines notification severity levels.
        /// @details Severity levels are ordered from
        /// the least to the most severe.
        enum class SeverityEnu : uint8_t
        {
            Ok      = 0, ///< Successful operation.
            Trace   = 1, ///< Detailed execution trace.
            Debug   = 2, ///< Debugging information.
            Info    = 3, ///< General information.
            Warning = 4, ///< Non-blocking issue.
            Error   = 5, ///< Operation failure.
            Fatal   = 6  ///< Critical failure.
        };

        /// @brief Determines whether a severity
        /// represents a failure.
        /// @param severity The severity to evaluate.
        /// @return True if the severity represents a failure.
        constexpr bool isFailure(SeverityEnu severity)
        {
            return severity >= SeverityEnu::Error;
        }

        /// @brief Returns the character associated
        /// with a severity level.
        /// @param severity The severity to convert.
        /// @return The corresponding character.
        inline char toChar(SeverityEnu severity)
        {
            switch (severity)
            {
                case SeverityEnu::Ok:      return 'O';
                case SeverityEnu::Trace:   return 'T';
                case SeverityEnu::Debug:   return 'D';
                case SeverityEnu::Info:    return 'I';
                case SeverityEnu::Warning: return 'W';
                case SeverityEnu::Error:   return 'E';
                case SeverityEnu::Fatal:   return 'F';
                default:                   return '?';
            }
        }
    }
}