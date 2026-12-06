cmake_minimum_required(VERSION 3.16)
project(network-manager-amneziawg VERSION 0.1.0 LANGUAGES NONE)

include(GNUInstallDirs)
include(CTest)

install(PROGRAMS scripts/awg-killswitch
        DESTINATION ${CMAKE_INSTALL_LIBEXECDIR}/network-manager-amneziawg)
install(FILES README.md DESTINATION ${CMAKE_INSTALL_DOCDIR})

if(BUILD_TESTING)
  add_test(NAME killswitch-static
           COMMAND sh ${CMAKE_CURRENT_SOURCE_DIR}/tests/test-killswitch-static.sh)
endif()
