//
// Created by Kirill "Raaveinm" on 10/11/26.
//

#include "logger/OatppLogger.hpp"

#include <string>

#include "oatpp/core/base/Environment.hpp"

namespace picasso::logger {
    namespace {
        v_uint32 toPriority(const domain::Logger::Level level) {
            switch (level) {
                case domain::Logger::Level::Debug: return oatpp::base::Logger::PRIORITY_D;
                case domain::Logger::Level::Info: return oatpp::base::Logger::PRIORITY_I;
                case domain::Logger::Level::Warning: return oatpp::base::Logger::PRIORITY_W;
                case domain::Logger::Level::Error: return oatpp::base::Logger::PRIORITY_E;
            }
            return oatpp::base::Logger::PRIORITY_E;
        }
    } // namespace

    void OatppLogger::log(const Level level, const std::string_view component, const std::string_view message) {
        try {
            const std::string text{message};
            // "%s", not the message itself: a '%' in an exception text would be parsed as a format
            oatpp::base::Environment::logFormatted(toPriority(level), std::string{component}, "%s", text.c_str());
        } catch (...) {
            // the port promises not to throw; a failed log line is not worth an error path
        }
    }
} // namespace picasso::logger
