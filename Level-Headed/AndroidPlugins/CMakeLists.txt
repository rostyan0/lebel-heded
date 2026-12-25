set(HEXAGON_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../Hexagon/Hexagon")
add_library(Hexagon SHARED
    "${HEXAGON_SOURCE_DIR}/Hexagon.cpp"
    "${HEXAGON_SOURCE_DIR}/Patch_Buffer.cpp"
    "${HEXAGON_SOURCE_DIR}/Patch_Reader.cpp"
    "${HEXAGON_SOURCE_DIR}/Patch_Writer.cpp"
    "${HEXAGON_SOURCE_DIR}/Qt_Code_Reader.cpp"
    "${HEXAGON_SOURCE_DIR}/Qt_Code_Writer.cpp"
    "${HEXAGON_SOURCE_DIR}/Value_Manipulator.cpp"
    "${HEXAGON_SOURCE_DIR}/File_Writer.cpp"
    "${HEXAGON_SOURCE_DIR}/Patch_Comparer.cpp"
    "${HEXAGON_SOURCE_DIR}/File_Comparer.cpp"
    "${HEXAGON_SOURCE_DIR}/Hexagon.h"
    "${HEXAGON_SOURCE_DIR}/Hexagon_Interface.h"
    "${HEXAGON_SOURCE_DIR}/Patch_Buffer.h"
    "${HEXAGON_SOURCE_DIR}/Patch_Strings.h"
    "${HEXAGON_SOURCE_DIR}/Patch_Reader.h"
    "${HEXAGON_SOURCE_DIR}/Patch_Writer.h"
    "${HEXAGON_SOURCE_DIR}/Qt_Code_Reader.h"
    "${HEXAGON_SOURCE_DIR}/Qt_Code_Writer.h"
    "${HEXAGON_SOURCE_DIR}/Qt_Code_Strings.h"
    "${HEXAGON_SOURCE_DIR}/Value_Manipulator.h"
    "${HEXAGON_SOURCE_DIR}/File_Writer.h"
    "${HEXAGON_SOURCE_DIR}/Patch_Comparer.h"
    "${HEXAGON_SOURCE_DIR}/File_Comparer.h"
    "${HEXAGON_SOURCE_DIR}/Hexagon_Error_Codes.h"
)
target_link_libraries(Hexagon PRIVATE Qt6::Core)

set(SEQUENTIAL_ARCHIVE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../Sequential_Archive/Sequential_Archive")
add_library(Sequential_Archive SHARED
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Sequential_Archive.cpp"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Packer.cpp"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Scrambler.cpp"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Reader.cpp"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Sequential_Archive.h"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Sequential_Archive_Interface.h"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Packer.h"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Scrambler.h"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Common_Data.h"
    "${SEQUENTIAL_ARCHIVE_SOURCE_DIR}/Reader.h"
)
target_link_libraries(Sequential_Archive PRIVATE Qt6::Core)
