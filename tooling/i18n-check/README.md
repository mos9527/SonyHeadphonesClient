# Client Localization Checker
---

## Native client builds

With a native client build configured in `build`, run both checks from the repository root.

```sh
cmake --build build --target check_i18n
```

To check only glyph coverage, run `cmake --build build --target check_i18n_glyphs`.
The checker loads the embedded PlexSansIcon font in ImGui without platform fonts.
For each locale listed in [`IsCompatibleWithDefaultFont`](../../client/I18N/Strings.hpp), it checks the language name and all translated strings, including English fallbacks.
A missing glyph fails the check and reports its Unicode code point and the first string that uses it.
Native client builds also run this check through CTest as `client-glyph-coverage`.

## Standalone translation check

This build checks for missing translations without requiring ImGui or SDL.

```sh
cmake -S tooling/i18n-check -B build-i18n
cmake --build build-i18n --target check_i18n
```

Run the resulting `tooling_I18NCheck` executable with `--locale fr` to check just French.
