################################################################
# Qwt Widget Library
# Copyright (C) The authors
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Create a staged directory tree and archive with the library sources,
# headers and generated headers for users embedding Qwt into their projects.
function(qwt_add_source_archive)
    set(_archive_root "${CMAKE_BINARY_DIR}/source_archive")
    set(_bundle_name "qwt-${QWT_VERSION_STRING}${QWT_VERSION_SUFFIX}-src")
    set(_bundle_dir "${_archive_root}/${_bundle_name}")

    if(WIN32)
        set(_archive_file
            "${CMAKE_BINARY_DIR}/${_bundle_name}.zip")
    else()
        set(_archive_file
            "${CMAKE_BINARY_DIR}/${_bundle_name}.tar.gz")
    endif()

    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/cmake")
    set(_script
        "${CMAKE_BINARY_DIR}/cmake/QwtSourceArchive.cmake")

    set(QWT_SOURCE_ARCHIVE_ROOT "${_archive_root}")
    set(QWT_SOURCE_ARCHIVE_BUNDLE "${_bundle_name}")
    set(QWT_SOURCE_ARCHIVE_FILE "${_archive_file}")
    set(QWT_SOURCE_ARCHIVE_EXPORT_HEADER "${QWT_EXPORT_HEADER}")

    configure_file(
        "${PROJECT_SOURCE_DIR}/cmake/QwtSourceArchive.cmake.in"
        "${_script}"
        @ONLY
    )

    add_custom_command(
        OUTPUT "${_archive_file}"
        COMMAND "${CMAKE_COMMAND}" -P "${_script}"
        DEPENDS
            "${_script}"
            ${QWT_SOURCES}
            ${QWT_HEADERS}
            ${QWT_PRIVATE_HEADERS}
            "${QWT_EXPORT_HEADER}"
            ${QWT_CLASS_HEADERS}
            "${PROJECT_SOURCE_DIR}/COPYING"
        COMMENT "Creating Qwt source archive"
        VERBATIM
    )

    # Packaging target: build explicitly with
    #   cmake --build <build-dir> --target source_archive
    add_custom_target(source_archive DEPENDS "${_archive_file}")

    set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES
        "${_archive_file}"
        "${_archive_root}"
    )
endfunction()

# Create a staged directory tree and archive with the complete source tree
# and the generated documentation for release archives.
function(qwt_add_release_archive)
    set(_archive_root "${CMAKE_BINARY_DIR}/release_archive")
    set(_bundle_name "qwt-${QWT_VERSION_STRING}${QWT_VERSION_SUFFIX}")
    set(_bundle_dir "${_archive_root}/${_bundle_name}")

    if(WIN32)
        set(_archive_file
            "${CMAKE_BINARY_DIR}/${_bundle_name}.zip")
    else()
        set(_archive_file
            "${CMAKE_BINARY_DIR}/${_bundle_name}.tar.gz")
    endif()

    set(_release_dirs
        .github
        cmake
        src
        designer
        examples
        playground
        tests
        doc
    )

    set(_release_files
        .gitignore
        CHANGES.md
        CLA.md
        CMakeLists.txt
        CONTRIBUTING.md
        COPYING
        INSTALL
        README
    )

    foreach(_dir IN LISTS _release_dirs)
        file(GLOB_RECURSE _dir_files
            RELATIVE "${PROJECT_SOURCE_DIR}"
            LIST_DIRECTORIES false
            "${PROJECT_SOURCE_DIR}/${_dir}/*"
        )
        list(APPEND _release_files ${_dir_files})
    endforeach()

    list(FILTER _release_files EXCLUDE REGEX
        "(^|/)\\.git(/|$)|(^|/)doc/(html|man)/|\\.swp$|~$")

    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/cmake")
    set(_file_list
        "${CMAKE_BINARY_DIR}/cmake/QwtReleaseFiles.txt")
    string(REPLACE ";" "\n" _files_text "${_release_files}")
    file(GENERATE OUTPUT "${_file_list}" CONTENT "${_files_text}\n")

    set(_script
        "${CMAKE_BINARY_DIR}/cmake/QwtReleaseArchive.cmake")

    set(QWT_RELEASE_ARCHIVE_ROOT "${_archive_root}")
    set(QWT_RELEASE_ARCHIVE_BUNDLE "${_bundle_name}")
    set(QWT_RELEASE_ARCHIVE_FILE "${_archive_file}")
    set(QWT_RELEASE_ARCHIVE_SOURCE_DIR "${PROJECT_SOURCE_DIR}")
    set(QWT_RELEASE_ARCHIVE_FILE_LIST "${_file_list}")

    set(QWT_RELEASE_ARCHIVE_DOC_HTML_DIR "${QWT_DOC_HTML_DIR}")

    set(QWT_RELEASE_ARCHIVE_DOC_MAN_DIR "")
    if(UNIX)
        set(QWT_RELEASE_ARCHIVE_DOC_MAN_DIR "${QWT_DOC_MAN_DIR}")
    endif()

    set(QWT_RELEASE_ARCHIVE_DOC_QCH_FILE "")
    if(TARGET doc_qch)
        set(QWT_RELEASE_ARCHIVE_DOC_QCH_FILE "${QWT_DOC_QCH_FILE}")
    endif()

    configure_file(
        "${PROJECT_SOURCE_DIR}/cmake/QwtReleaseArchive.cmake.in"
        "${_script}"
        @ONLY
    )

    set(_release_depends
        "${_script}"
        "${_file_list}"
    )

    foreach(_file IN LISTS _release_files)
        list(APPEND _release_depends "${PROJECT_SOURCE_DIR}/${_file}")
    endforeach()

    list(APPEND _release_depends "${QWT_DOC_HTML_STAMP}")
    if(UNIX)
        list(APPEND _release_depends "${QWT_DOC_MAN_STAMP}")
    endif()
    if(TARGET doc_qch)
        list(APPEND _release_depends "${QWT_DOC_QCH_STAMP}")
    endif()

    add_custom_command(
        OUTPUT "${_archive_file}"
        COMMAND "${CMAKE_COMMAND}" -P "${_script}"
        DEPENDS ${_release_depends}
        COMMENT "Creating Qwt release archive"
        VERBATIM
    )

    # Packaging target: build explicitly with
    #   cmake --build <build-dir> --target release_archive
    add_custom_target(release_archive DEPENDS "${_archive_file}")

    add_dependencies(release_archive doc)
    if(UNIX)
        add_dependencies(release_archive doc_man)
    endif()
    if(TARGET doc_qch)
        add_dependencies(release_archive doc_qch)
    endif()

    set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_CLEAN_FILES
        "${_archive_file}"
        "${_archive_root}"
    )
endfunction()
