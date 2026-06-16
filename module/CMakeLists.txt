set(CMAKE_C_STANDARD_REQUIRED ON)

# Module info
add_definitions(-D__KERNEL__ -DMODULE)

# Find kernel headers
list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
find_package(KernelHeaders REQUIRED)
include_directories(${KERNELHEADERS_INCLUDE_DIRS} ${PROJECT_SOURCE_DIR}/include)

# Set module envs
set(MODULE_FILE procinfo.ko)
set(MODULE_SRCS)
list(APPEND MODULE_SRCS procinfo.c)
set(KBUILD_CMD ${CMAKE_MAKE_PROGRAM} -C ${KERNELHEADERS_DIR} M=${CMAKE_CURRENT_BINARY_DIR})

# Configure Kbuild file
string(REPLACE ";" " " MODULE_SRCS_STR "${MODULE_SRCS}")
configure_file(Kbuild.in Kbuild @ONLY)

# Make the source files accessible to the internal Makefile
foreach(src ${MODULE_SRCS})
    configure_file(${src} ${src} COPYONLY)
endforeach()

add_custom_command(OUTPUT ${MODULE_FILE}
        COMMAND ${KBUILD_CMD} modules
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DEPENDS ${MODULE_SRCS} ${CMAKE_CURRENT_BINARY_DIR}/Kbuild
        VERBATIM)
add_custom_target(module ALL DEPENDS ${MODULE_FILE})

# create dummy module target - for parse c files only!
add_library(module-target EXCLUDE_FROM_ALL procinfo.c)
