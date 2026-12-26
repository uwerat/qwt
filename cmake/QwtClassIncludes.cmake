################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Generated forwarding headers (class -> qwt_*.h).

set(_qwt_classincludes_dir "${PROJECT_BINARY_DIR}/classincludes")
file(MAKE_DIRECTORY "${_qwt_classincludes_dir}")

set(QWT_CLASS_HEADERS)

function(_qwt_add_class_include class header)
    set(_file "${_qwt_classincludes_dir}/${class}")

    file(GENERATE OUTPUT "${_file}"
        CONTENT "#include \"${header}\" // IWYU pragma: export\n"
    )

    list(APPEND QWT_CLASS_HEADERS "${_file}")
    set(QWT_CLASS_HEADERS "${QWT_CLASS_HEADERS}" PARENT_SCOPE)
endfunction()

# Generate a forwarding header for every exported class and every
# namespace or template class in an enabled header.
foreach(_header IN LISTS QWT_HEADERS)
    get_filename_component(_header_name "${_header}" NAME)

    file(STRINGS "${_header}" _lines
        REGEX "(^|[^A-Za-z0-9_])(class|struct)[ \t]+QWT_EXPORT[ \t]+[A-Za-z_][A-Za-z0-9_]*"
    )
    foreach(_line IN LISTS _lines)
        string(REGEX REPLACE
            "^.*(class|struct)[ \t]+QWT_EXPORT[ \t]+([A-Za-z_][A-Za-z0-9_]*).*$"
            "\\2" _class "${_line}"
        )
        _qwt_add_class_include("${_class}" "${_header_name}")
    endforeach()

    file(STRINGS "${_header}" _lines
        REGEX "^[ \t]*namespace[ \t]+Qwt[A-Za-z0-9_]*"
    )
    foreach(_line IN LISTS _lines)
        string(REGEX REPLACE
            "^[ \t]*namespace[ \t]+(Qwt[A-Za-z0-9_]*).*$"
            "\\1" _namespace "${_line}"
        )
        _qwt_add_class_include("${_namespace}" "${_header_name}")
    endforeach()

    file(READ "${_header}" _content)
    string(REGEX MATCHALL
        "template[ \t]*<[^\n]*>[ \t\r\n]*(class|struct)[ \t]+(Qwt[A-Za-z0-9_]*)[^;{]*\\{"
        _matches "${_content}"
    )
    foreach(_match IN LISTS _matches)
        string(REGEX REPLACE
            "^.*(class|struct)[ \t]+(Qwt[A-Za-z0-9_]*).*$"
            "\\2" _class "${_match}"
        )
        _qwt_add_class_include("${_class}" "${_header_name}")
    endforeach()
endforeach()

# Utility headers without a matching class, namespace or template declaration.
_qwt_add_class_include("QwtGlobal" "qwt_global.h")
_qwt_add_class_include("QwtMath" "qwt_math.h")

# Remove forwarding headers left over from previous configurations.
file(GLOB _qwt_existing_classincludes "${_qwt_classincludes_dir}/*")
foreach(_file IN LISTS _qwt_existing_classincludes)
    list(FIND QWT_CLASS_HEADERS "${_file}" _index)
    if(_index EQUAL -1)
        file(REMOVE "${_file}")
    endif()
endforeach()
