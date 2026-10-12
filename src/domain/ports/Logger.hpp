//
// Created by Kirill "Raaveinm" on 10/11/26.
//

#pragma once

#include <string_view>

namespace picasso::domain {
    /**
     * Diagnostics for code that must not see oat++. app/ wires an implementation that
     * ends up in the same console + CSV sink as everything else.
     *
     * Implementations must not throw into the caller - logging is usually done from
     * inside an error path that is already handling something.
     */
    class Logger {
    public:
        enum class Level {
            Debug,
            Info,
            Warning,
            Error,
        };

        virtual ~Logger() = default;

        virtual void log(Level level, std::string_view component, std::string_view message) = 0;
    };

    class NullLogger final : public Logger {
    public:
        void log(Level, std::string_view, std::string_view) override {}
    };
} // namespace picasso::domain
