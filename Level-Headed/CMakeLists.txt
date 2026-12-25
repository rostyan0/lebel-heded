cmake_minimum_required(VERSION 3.14)

project(Level-Headed LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -Wdeprecated -Werror")

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)

set(SOURCES
    ../../C_Common_Code/Qt/Git_Update_Checker/Git_Update_Checker.cpp
    ../../C_Common_Code/Qt/Qt_App_Theme_Fixes/Fusion_Fixes.cpp
    ../../C_Common_Code/Qt/Readable_Config_File/Readable_Config_File.cpp
    ../../C_Common_Code/Qt/Random/Random.cpp
    Main_Window.cpp
    Main.cpp
    Plugin_Handler.cpp
    CLI_Passthrough.cpp
    Update_Checker.cpp
    Update_Dialog.cpp
)

set(HEADERS
    Main_Window.h
    ../../C_Common_Code/Qt/Git_Update_Checker/Git_Update_Checker.h
    ../../C_Common_Code/Qt/Qt_App_Theme_Fixes/Fusion_Fixes.h
    ../../C_Common_Code/Qt/Readable_Config_File/Readable_Config_File.h
    ../../C_Common_Code/Qt/Random/Random.h
    ../Common_Files/Version.h
    Plugin_Handler.h
    Common_Strings.h
    Interpreter_Interface.h
    CLI_Passthrough.h
    Update_Checker.h
    Update_Dialog.h
)

set(FORMS
    Main_Window.ui
    Update_Dialog.ui
)

set(RC_FILE Level-Headed.rc)

# Remove WIN32 if you want the console window
qt_add_executable(${PROJECT_NAME} WIN32 MANUAL_FINALIZATION
    ${SOURCES}
    ${HEADERS}
    ${FORMS}
    ${RC_FILE}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
)

if(ANDROID)
    add_subdirectory(../SMB1/SMB1_Compliance_Generator plugins/SMB1_Compliance_Generator)
    add_subdirectory(../SMB1/SMB1_Compliance_To_SMB1 plugins/SMB1_Compliance_To_SMB1)
    add_subdirectory(../SMB1/SMB1_Writer plugins/SMB1_Writer)
    add_subdirectory(../../Hexagon/Hexagon plugins/Hexagon)
    add_subdirectory(../../Sequential_Archive/Sequential_Archive plugins/Sequential_Archive)

    foreach(plugin_target IN ITEMS
            SMB1_Compliance_Generator
            SMB1_Compliance_To_SMB1
            SMB1_Writer
            Hexagon
            Sequential_Archive)
        set_target_properties(${plugin_target} PROPERTIES
            PREFIX "lib"
            OUTPUT_NAME "${plugin_target}"
            SUFFIX ".so"
            LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/android-plugins"
        )
        target_compile_options(${plugin_target} PRIVATE -Wno-error)
        add_dependencies(${PROJECT_NAME} ${plugin_target})
    endforeach()

    set_target_properties(${PROJECT_NAME} PROPERTIES
        QT_ANDROID_MIN_SDK_VERSION 21
        QT_ANDROID_TARGET_SDK_VERSION 31
        QT_ANDROID_EXTRA_LIBS
            "${CMAKE_BINARY_DIR}/android-plugins/libSMB1_Compliance_Generator.so;${CMAKE_BINARY_DIR}/android-plugins/libSMB1_Compliance_To_SMB1.so;${CMAKE_BINARY_DIR}/android-plugins/libSMB1_Writer.so;${CMAKE_BINARY_DIR}/android-plugins/libHexagon.so;${CMAKE_BINARY_DIR}/android-plugins/libSequential_Archive.so"
    )
endif()

qt_finalize_executable(${PROJECT_NAME})

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
