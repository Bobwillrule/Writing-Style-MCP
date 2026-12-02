execute_process(
    COMMAND "${PROGRAM}" --version
    RESULT_VARIABLE status
    OUTPUT_VARIABLE output
    ERROR_VARIABLE diagnostics
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

if(NOT status STREQUAL "0" OR NOT output STREQUAL EXPECTED OR NOT diagnostics STREQUAL "")
    message(FATAL_ERROR
        "Expected '${EXPECTED}' on stdout. Exit: ${status}, stdout: '${output}', stderr: '${diagnostics}'")
endif()
