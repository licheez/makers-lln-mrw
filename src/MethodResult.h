#pragma once

#include "MethodResultBase.h"

namespace makerslln
{
    namespace mrw
    {
        /// @brief Represents a method result containing data.
        /// @tparam T The type of the returned data.
        template<typename T>
        class MethodResult : public MethodResultBase
        {
        public:
            /// @brief Creates an empty successful result.
            MethodResult() = default;

            /// @brief Creates a successful result with data.
            /// @param data The returned data.
            explicit MethodResult(const T& data)
                : _data(data),
                  _hasData(true)
            {
            }

            /// @brief Determines whether data has been assigned.
            /// @return True if data has been assigned.
            bool hasData() const
            {
                return _hasData;
            }

            /// @brief Returns the result data.
            /// @return A read-only reference to the data.
            /// @pre hasData() must return true.
            const T& data() const
            {
                return _data;
            }

            /// @brief Assigns data to the result.
            /// @param data The data to assign.
            void setData(const T& data)
            {
                _data = data;
                _hasData = true;
            }

        private:
            /// @brief The result data.
            T _data{};

            /// @brief Indicates whether data has been assigned.
            bool _hasData = false;
        };

        /// @brief Represents a method result without data.
        template<>
        class MethodResult<void> : public MethodResultBase
        {
        public:
            /// @brief Creates an empty successful result.
            MethodResult() = default;
        };
    }
}