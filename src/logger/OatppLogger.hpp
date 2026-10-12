//
// Created by Kirill "Raaveinm" on 10/11/26.
//

#pragma once

#include <string_view>

#include "domain/ports/Logger.hpp"

namespace picasso::logger {
    /*
     * domain::Logger -> oatpp::base::Environment. Whatever logger the Environment was
     * initialised with (CsvLogger in app::run) receives the line, so service/ logs land
     * in the console and the daily CSV like every other module's.
     */
    class OatppLogger final : public domain::Logger {
    public:
        void log(Level level, std::string_view component, std::string_view message) override;
    };
} // namespace picasso::logger
