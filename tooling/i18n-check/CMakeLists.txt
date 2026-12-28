cmake_minimum_required(VERSION 3.20)
if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(I18NCheck LANGUAGES CXX)
endif ()

set(I18N_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../client/I18N")
if (NOT TARGET Client_I18N)
    add_subdirectory("${I18N_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/Client_I18N")
endif ()

# Match the ID even when clang-format puts it on the next line.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${I18N_DIR}/Default.cpp")
file(READ "${I18N_DIR}/Default.cpp" default_source)
string(REGEX MATCHALL "_Def\\([ \t\r\n]*[A-Za-z_][A-Za-z0-9_]*," default_definitions "${default_source}")
set(text_names "")
foreach (definition IN LISTS default_definitions)
    string(REGEX REPLACE "_Def\\([ \t\r\n]*([A-Za-z_][A-Za-z0-9_]*)," "\\1" text_id "${definition}")
    string(APPEND text_names "    case i18n::TextId::${text_id}: return \"${text_id}\";\n")
endforeach ()
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/I18NTextNames.inc" "${text_names}")

add_executable(tooling_I18NCheck I18NCheck.cpp)
target_link_libraries(tooling_I18NCheck PRIVATE Client_I18N)
target_include_directories(tooling_I18NCheck PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
if (MSVC)
    target_compile_options(tooling_I18NCheck PRIVATE /utf-8)
endif ()

add_custom_target(check_i18n
    COMMAND tooling_I18NCheck
    DEPENDS tooling_I18NCheck
    USES_TERMINAL
    VERBATIM
)

# Standalone translation checks have no ImGui or SDL dependency.
if (MDR_BUILD_CLIENT)
    add_executable(tooling_I18NGlyphCheck GlyphCoverage.cpp "${I18N_DIR}/../Fonts/PlexSansIcon.c")
    target_link_libraries(tooling_I18NGlyphCheck PRIVATE Client_I18N ImGuiSDL3)
    target_include_directories(tooling_I18NGlyphCheck PRIVATE "${CMAKE_CURRENT_BINARY_DIR}")
    add_custom_target(check_i18n_glyphs
        COMMAND tooling_I18NGlyphCheck
        DEPENDS tooling_I18NGlyphCheck
        USES_TERMINAL
        VERBATIM
    )
    add_dependencies(check_i18n check_i18n_glyphs)
endif ()
