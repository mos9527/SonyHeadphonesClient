#include "Strings.hpp"

namespace i18n
{
    namespace
    {
        constexpr std::array<const StringTable*, static_cast<std::size_t>(AppLocale::NUM_LOCALES)> kStringTables = []
        {
            std::array<const StringTable*, static_cast<std::size_t>(AppLocale::NUM_LOCALES)> tables{};
            tables[static_cast<std::size_t>(AppLocale::DEFAULT)] = &kDefault;
            tables[static_cast<std::size_t>(AppLocale::SIMPLIFIED_CHINESE)] = &kSimplifiedChinese;
            tables[static_cast<std::size_t>(AppLocale::TRADITIONAL_CHINESE)] = &kTraditionalChinese;
            tables[static_cast<std::size_t>(AppLocale::JAPANESE)] = &kJapanese;
            tables[static_cast<std::size_t>(AppLocale::KOREAN)] = &kKorean;
            tables[static_cast<std::size_t>(AppLocale::FRENCH)] = &kFrench;
            return tables;
        }();
    }

    const StringTable* GetStringTable(AppLocale locale)
    {
        const std::size_t localeIndex = static_cast<std::size_t>(locale);
        return localeIndex < kStringTables.size() ? kStringTables[localeIndex] : nullptr;
    }

    const char* Translate(TextId id, AppLocale locale)
    {
        const std::size_t index = Index(id);
        if (index >= kDefault.size())
            return "";

        if (const StringTable* table = GetStringTable(locale))
        {
            const char* text = (*table)[index];
            if (text && *text)
                return text;
        }
        return kDefault[index];
    }
}
