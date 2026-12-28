#include <cstdio>
#include <set>
#include <SDL3/SDL_stdinc.h>
#include <imgui.h>
#include "Fonts/PlexSansIcon.h"
#include "TextName.hpp"

int main()
{
    // An isolated atlas keeps platform fallback fonts from masking gaps in the embedded font.
    IMGUI_CHECKVERSION();
    ImFontAtlas atlas;
    ImFont* font = atlas.AddFontFromMemoryCompressedBase85TTF(kEmbedFontPlexSansIcon, 15.0f);
    if (!font)
    {
        std::fprintf(stderr, "Failed to load the embedded PlexSansIcon font\n");
        return 1;
    }

    bool failed = false;
    for (int index = 0; index < static_cast<int>(AppLocale::NUM_LOCALES); ++index)
    {
        const auto locale = static_cast<AppLocale>(index);
        if (!IsCompatibleWithDefaultFont(locale))
            continue;

        const char* name = format_as(locale);
        const auto* strings = i18n::GetStringTable(locale);
        if (!strings)
        {
            std::fprintf(stderr, "%s has no registered string table\n", name);
            failed = true;
            continue;
        }

        std::set<Uint32> seen;
        auto check = [&](const char* id, const char* text)
        {
            while (const Uint32 cp = SDL_StepUTF8(&text, nullptr))
            {
                if (cp == '\n' || cp == '\r' || cp == '\t' || !seen.insert(cp).second)
                    continue;
                if (cp == SDL_INVALID_UNICODE_CODEPOINT || cp > IM_UNICODE_CODEPOINT_MAX ||
                    !font->IsGlyphInFont(static_cast<ImWchar>(cp)))
                {
                    std::fprintf(stderr, "%s [%s] cannot render U+%04X with PlexSansIcon\n", name, id, cp);
                    failed = true;
                }
            }
        };
        check("format_as", name);
        for (std::size_t i = 0; i < strings->size(); ++i)
        {
            const auto id = static_cast<i18n::TextId>(i);
            check(TextName(id), i18n::Translate(id, locale));
        }
        std::printf("%s checked %zu distinct code points\n", name, seen.size());
    }
    return failed ? 1 : 0;
}
