FILE(GLOB_RECURSE UBX_PARSER_SOURCES "${CMAKE_CURRENT_LIST_DIR}/../components/ubx_parser/*.cpp")
FILE(GLOB_RECURSE DRIVERS_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/drivers/**/*.cpp")
FILE(GLOB_RECURSE SYSTEMS_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/systems/**/*.cpp")

#Define source files
set(SRCS
    ${DRIVERS_SOURCES}
    ${UBX_PARSER_SOURCES}
    ${SYSTEMS_SOURCES}
    "main.cpp"
    "rally_tracking_app.cpp"
    
)

set(INCLUDE_DIRS
    "."
    "${CMAKE_CURRENT_LIST_DIR}/../components/ubx_parser"
)

idf_component_register(
    SRCS ${SRCS}
    INCLUDE_DIRS ${INCLUDE_DIRS}
)

# Set component-specific compiler options
# target_compile_options(${COMPONENT_LIB} PRIVATE -std=c++11)

# Add compiler definition to bypass the problematic macro assertion
# target_compile_definitions(${COMPONENT_LIB} PRIVATE 
#     "CHOOSE_MACRO_VA_ARG(...)=2"  # Force the macro to return 2 to satisfy the assertion
# )