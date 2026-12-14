find_package (Qt5Test 5 REQUIRED)

#
# Compiler options
#
set (CMAKE_CXX_STANDARD 11)
add_compile_options ("$<$<COMPILE_LANGUAGE:Fortran>:-Wall;-Wno-conversion;-fno-second-underscore;-fno-f2c>")
add_compile_options ("$<$<AND:$<COMPILE_LANGUAGE:Fortran>,$<CONFIG:Debug>>:-fbounds-check>")
add_compile_options ("$<$<AND:$<COMPILE_LANGUAGE:Fortran>,$<NOT:$<CONFIG:Debug>>>:-funroll-all-loops>")
add_compile_options ("$<$<AND:$<OR:$<COMPILE_LANGUAGE:C>,$<COMPILE_LANGUAGE:CXX>>,$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>>>:-Wall;-Wextra>")
add_compile_options ("$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:GNU>>:-Wno-pragmas>")
add_compile_options ("$<$<AND:$<OR:$<C_COMPILER_ID:GNU>,$<CXX_COMPILER_ID:GNU>>,$<NOT:$<CONFIG:Debug>>>:-fdata-sections;-ffunction-sections>")
if (${OPENMP_FOUND} OR APPLE)
  add_compile_options ("$<$<AND:$<OR:$<COMPILE_LANGUAGE:C>,$<COMPILE_LANGUAGE:CXX>>,$<C_COMPILER_ID:GNU>>:${OpenMP_C_FLAGS}>")
endif ()

# Tell CMake to run moc when necessary
set (CMAKE_AUTOMOC ON)
include_directories (${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_SOURCE_DIR})

add_executable (test_qt_helpers test_qt_helpers.cpp)
target_link_libraries (test_qt_helpers wsjt_qt Qt5::Test)
add_test (test_qt_helpers test_qt_helpers)
add_subdirectory (unit/hrd)
add_subdirectory (unit/packjt77)

add_executable (test_http_user_agent test_http_user_agent.cpp)
target_link_libraries (test_http_user_agent wsjt_qt Qt5::Test)
add_test (test_http_user_agent test_http_user_agent)

add_executable (test_emulate_split_transceiver test_emulate_split_transceiver.cpp)
target_link_libraries (test_emulate_split_transceiver Boost::log wsjt_qt Qt5::Test Qt5::Network Qt5::Widgets)
add_test (test_emulate_split_transceiver test_emulate_split_transceiver)

add_executable (test_bwf_file test_bwf_file.cpp)
target_link_libraries (test_bwf_file wsjt_qt wsjt_qtmm Qt5::Test Qt5::Multimedia)
add_test (test_bwf_file test_bwf_file)

add_executable (test_cabrillo_encoding test_cabrillo_encoding.cpp)
target_link_libraries (test_cabrillo_encoding Qt5::Test Qt5::Core)
add_test (test_cabrillo_encoding test_cabrillo_encoding)

qt5_wrap_ui (export_cabrillo_test_ui ${CMAKE_SOURCE_DIR}/widgets/ExportCabrillo.ui)
add_executable (test_export_cabrillo_dialog test_export_cabrillo_dialog.cpp ${export_cabrillo_test_ui})
set_target_properties (test_export_cabrillo_dialog PROPERTIES AUTOUIC OFF)
target_link_libraries (test_export_cabrillo_dialog Qt5::Test Qt5::Widgets)
add_test (test_export_cabrillo_dialog test_export_cabrillo_dialog)
set_tests_properties (test_export_cabrillo_dialog PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

add_executable (test_swiss_contest test_swiss_contest.cpp ${CMAKE_SOURCE_DIR}/logbook/SwissContest.cpp)
target_link_libraries (test_swiss_contest Qt5::Test Qt5::Core)
add_test (test_swiss_contest test_swiss_contest)

add_executable (test_call_ranker test_call_ranker.cpp ${CMAKE_SOURCE_DIR}/logbook/CallRanker.cpp)
target_link_libraries (test_call_ranker Qt5::Test Qt5::Core)
add_test (test_call_ranker test_call_ranker)

add_executable (test_qrz_logbook test_qrz_logbook.cpp
  ${CMAKE_SOURCE_DIR}/logbook/AdifRecords.cpp ${CMAKE_SOURCE_DIR}/Network/QrzLogbook.cpp)
target_link_libraries (test_qrz_logbook Qt5::Test Qt5::Network Qt5::Core)
add_test (test_qrz_logbook test_qrz_logbook)
