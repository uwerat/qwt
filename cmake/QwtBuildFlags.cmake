################################################################
# Qwt Widget Library
# Copyright (C) The authors
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Apply compiler, language and warning build flags.
function(qwt_apply_build_flags)
    # Qt >= 5.6 and C++11 are the minimum requirements;
    # Qt 6 switches to C++17.
    if(QT_VERSION_MAJOR GREATER_EQUAL 6)
        set(CMAKE_CXX_STANDARD 17 PARENT_SCOPE)
    else()
        set(CMAKE_CXX_STANDARD 11 PARENT_SCOPE)
    endif()
    set(CMAKE_CXX_STANDARD_REQUIRED ON PARENT_SCOPE)
    set(CMAKE_CXX_EXTENSIONS OFF PARENT_SCOPE)

    # Hide symbols by default; public symbols are exported with QWT_EXPORT.
    set(CMAKE_C_VISIBILITY_PRESET hidden PARENT_SCOPE)
    set(CMAKE_CXX_VISIBILITY_PRESET hidden CACHE STRING
        "Default symbol visibility for C++ targets")
    set(CMAKE_VISIBILITY_INLINES_HIDDEN ON CACHE BOOL
        "Hide inline symbols with hidden visibility")

    # Disable Qt keywords.
    add_compile_definitions(QT_NO_KEYWORDS)

    if(MSVC)
        add_compile_options(/MP)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-Wall -Wextra)

        if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
            include(CheckCXXCompilerFlag)
            check_cxx_compiler_flag(-Wsuggest-override
                QWT_HAVE_SUGGEST_OVERRIDE)
            if(QWT_HAVE_SUGGEST_OVERRIDE)
                add_compile_options(-Wsuggest-override)
            endif()

            add_compile_options(-fno-math-errno -funsafe-math-optimizations)
        endif()
    endif()
endfunction()

# Apply optional sanitizer build flags.
function(qwt_apply_sanitizer_flags)
    if(QWT_ENABLE_ASAN)
        include(CheckCXXCompilerFlag)

        if(MSVC)
            set(_qwt_asan_flag "/fsanitize=address")
            set(_qwt_asan_compile_options "/fsanitize=address")
        elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            set(_qwt_asan_flag "-fsanitize=address")
            set(_qwt_asan_compile_options
                "-fsanitize=address"
                "-fno-omit-frame-pointer"
            )
        else()
            message(FATAL_ERROR
                "QWT_ENABLE_ASAN is not supported by "
                "${CMAKE_CXX_COMPILER_ID}.")
        endif()

        # The sanitizer flag has to be passed to the linker as well.
        set(_qwt_asan_saved_link_options "${CMAKE_REQUIRED_LINK_OPTIONS}")
        set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_asan_flag}")
        check_cxx_compiler_flag("${_qwt_asan_flag}" QWT_HAVE_ASAN)
        set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_asan_saved_link_options}")
        unset(_qwt_asan_saved_link_options)

        if(NOT QWT_HAVE_ASAN)
            message(FATAL_ERROR
                "AddressSanitizer is not supported by "
                "${CMAKE_CXX_COMPILER_ID} (flag: ${_qwt_asan_flag}).")
        endif()

        add_compile_options(${_qwt_asan_compile_options})
        add_link_options("${_qwt_asan_flag}")
    endif()

    if(QWT_ENABLE_UBSAN)
        include(CheckCXXCompilerFlag)

        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
            set(_qwt_ubsan_flag "-fsanitize=undefined")
            set(_qwt_ubsan_compile_options
                "-fsanitize=undefined"
                "-fno-sanitize-recover=all"
            )
        else()
            message(FATAL_ERROR
                "QWT_ENABLE_UBSAN is not supported by "
                "${CMAKE_CXX_COMPILER_ID}.")
        endif()

        # The sanitizer flag has to be passed to the linker as well.
        set(_qwt_ubsan_saved_link_options "${CMAKE_REQUIRED_LINK_OPTIONS}")
        set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_ubsan_flag}")
        check_cxx_compiler_flag("${_qwt_ubsan_flag}" QWT_HAVE_UBSAN)
        set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_ubsan_saved_link_options}")
        unset(_qwt_ubsan_saved_link_options)

        if(NOT QWT_HAVE_UBSAN)
            message(FATAL_ERROR
                "UndefinedBehaviorSanitizer is not supported by "
                "${CMAKE_CXX_COMPILER_ID} (flag: ${_qwt_ubsan_flag}).")
        endif()

        add_compile_options(${_qwt_ubsan_compile_options})
        add_link_options("${_qwt_ubsan_flag}")
    endif()
endfunction()
