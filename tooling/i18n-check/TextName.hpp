#pragma once

#include "Strings.hpp"

inline const char* TextName(i18n::TextId id)
{
    switch (id)
    {
#include "I18NTextNames.inc"
    default:
        return "<unknown>";
    }
}
