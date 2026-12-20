#======================== Unit tests configuration ============================#
# Unit tests of CoreSync module. Registered in module CMakeLists.txt by
# UnitTesting_AddPath() and created by UnitTesting_Generate() in "UnitTest"
# build (see EmBi_Platform/CMake/UnitTesting/README.md).

get_filename_component(CORESYNC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
get_filename_component(MCAL_DIR "${CORESYNC_DIR}/../.." ABSOLUTE)

UnitTesting_Add_Test(
    NAME            CoreSync
    TEST_SOURCE     Test_CoreSync.c
    UUT_SOURCES     ${CORESYNC_DIR}/CoreSync.c
    MOCK_HEADERS    ${MCAL_DIR}/Hsem/Hsem_Port.h
    INCLUDE_DIRS    ${CORESYNC_DIR}
                    ${MCAL_DIR}/Hsem
    LINK_LIBS       ut_CmsisHost                        # CMSIS core intrinsics on host
    FORCE_INCLUDES  ${UNIT_TESTING_CMSIS_HOST_HEADER}   # Replaces cmsis_gcc.h
    HOST_LIBS       Ral_Lib                             # Device header included by Hsem_Types.h
    COVERAGE_EXCLUDE ".*/Ral/.*"
)
