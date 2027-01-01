execute_process(
    COMMAND "${NEOPM_EXECUTABLE}" help
    RESULT_VARIABLE help_result
    OUTPUT_VARIABLE help_output
    ERROR_VARIABLE help_error
)

if(NOT "${help_result}" STREQUAL "0")
    message(FATAL_ERROR "neopm help failed: ${help_error}")
endif()

if(NOT help_output MATCHES "Usage: neopm <command>" OR
   NOT help_output MATCHES "help")
    message(FATAL_ERROR "neopm help output is incomplete: ${help_output}")
endif()

execute_process(
    COMMAND "${NEOPM_EXECUTABLE}" unknown
    RESULT_VARIABLE unknown_result
    ERROR_VARIABLE unknown_error
)

if(NOT "${unknown_result}" STREQUAL "2")
    message(FATAL_ERROR "Unknown commands should return exit code 2")
endif()

if(NOT unknown_error MATCHES "Unknown command: unknown")
    message(FATAL_ERROR "Unknown command error was not reported: ${unknown_error}")
endif()
