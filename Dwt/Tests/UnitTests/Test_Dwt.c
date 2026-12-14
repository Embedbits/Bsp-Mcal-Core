/**
 * \author Mr.Nobody
 * \file Test_Dwt.c
 * \ingroup Dwt
 * \brief Unit tests of Data Watchpoint and Trace Unit (DWT) module.
 *
 * STM32C0 (Cortex-M0+) has no cycle counter and no profiling counters - Dwt.c
 * keeps the common public interface without hardware access. Tests verify the
 * defined results of all functions (error, 0, no effect) and that no core
 * register is written (SCB area emulated by RegMem).
 */

/* ============================= INCLUDES =================================== */
#include "unity.h"                          /* Unity testing framework        */
#include "RegMem.h"                         /* Register memory emulation      */
#include "Dwt_Port.h"                       /* Module under test              */
#include "Stm32.h"                          /* SCB registers                  */
/* ============================= TYPEDEFS =================================== */

/* ======================= FORWARD DECLARATIONS ============================= */

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** Marker value of output parameters - must stay unchanged */
#define UT_DWT_MARKER                       ( 0xA5A5A5A5u )

/* ============================== MACROS ==================================== */

/* ========================= EXPORTED VARIABLES ============================= */

/* ========================== LOCAL VARIABLES =============================== */

/* ============================ TEST FIXTURE ================================ */

void setUp( void )
{
    TEST_ASSERT_EQUAL( REGMEM_REQUEST_OK, RegMem_Reset() );
}


void tearDown( void )
{
    /* Nothing to clean up */
}

/* =============================== TESTS ==================================== */

/**
 * \brief   Dwt_Get_ModuleVersion() returns version of the module.
 *
 * \par Expected results
 * - Version is 1.1.0.
 */
void Ut_Dwt_Get_ModuleVersion_ReturnsVersion( void )
{
    dwt_ModuleVersion_t version = Dwt_Get_ModuleVersion();

    TEST_ASSERT_EQUAL_UINT8( 1u, version.Major );
    TEST_ASSERT_EQUAL_UINT8( 1u, version.Minor );
    TEST_ASSERT_EQUAL_UINT8( 0u, version.Patch );
}


/**
 * \brief   Dwt_Init() and Dwt_Get_DefaultConfig() return error (no counters on Cortex-M0+).
 *
 * \details Calls both functions with a configuration and with DWT_NULL_PTR.
 *
 * \par Expected results
 * - DWT_REQUEST_ERROR in all cases, the configuration is not written.
 */
void Ut_Dwt_Init_GetDefaultConfig_NotSupported_ReturnError( void )
{
    dwt_Config_t config =
    {
        .CycleCounterState     = DWT_FUNCTION_ACTIVE,
        .CpiCounterState       = DWT_FUNCTION_ACTIVE,
        .ExceptionCounterState = DWT_FUNCTION_ACTIVE,
        .SleepCounterState     = DWT_FUNCTION_ACTIVE,
        .LoadStoreCounterState = DWT_FUNCTION_ACTIVE,
        .FoldCounterState      = DWT_FUNCTION_ACTIVE
    };

    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Init( &config ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Init( DWT_NULL_PTR ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_DefaultConfig( &config ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_DefaultConfig( DWT_NULL_PTR ) );

    TEST_ASSERT_EQUAL( DWT_FUNCTION_ACTIVE, config.CycleCounterState );
    TEST_ASSERT_EQUAL( DWT_FUNCTION_ACTIVE, config.FoldCounterState );
}


/**
 * \brief   State, frequency and elapsed time getters return error.
 *
 * \details Calls the getters with output variables preset to a marker and with DWT_NULL_PTR.
 *
 * \par Expected results
 * - DWT_REQUEST_ERROR in all cases, outputs keep the marker.
 */
void Ut_Dwt_Getters_NotSupported_ReturnErrorWithoutWrite( void )
{
    dwt_FunctionState_t state   = DWT_FUNCTION_ACTIVE;
    dwt_Frequency_Hz_t  freq    = UT_DWT_MARKER;
    dwt_Time_us_t       elapsed = UT_DWT_MARKER;

    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_State( &state ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_State( DWT_NULL_PTR ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_CycleFrequency( &freq ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_CycleFrequency( DWT_NULL_PTR ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_ElapsedTime_us( 0u, &elapsed ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_ElapsedTime_us( 0u, DWT_NULL_PTR ) );

    TEST_ASSERT_EQUAL( DWT_FUNCTION_ACTIVE, state );
    TEST_ASSERT_EQUAL_HEX32( UT_DWT_MARKER, freq );
    TEST_ASSERT_EQUAL_HEX32( UT_DWT_MARKER, elapsed );
}


/**
 * \brief   Counter getters return 0, reset functions have no effect.
 *
 * \details Calls all reset functions, Dwt_Deinit() and Dwt_Task(), then all counter
 *          getters. SCB registers are preset.
 *
 * \par Expected results
 * - Every counter getter returns 0.
 * - SCB registers keep the preset values (no core register access).
 */
void Ut_Dwt_Counters_NotSupported_ReturnZeroWithoutRegisterAccess( void )
{
    SCB->SCR  = 0x00000014u;
    SCB->VTOR = 0x20000000u;

    Dwt_Reset_CycleCounter();
    Dwt_Reset_CpiCounter();
    Dwt_Reset_ExceptionCounter();
    Dwt_Reset_SleepCounter();
    Dwt_Reset_LoadStoreCounter();
    Dwt_Reset_FoldCounter();
    Dwt_Deinit();
    Dwt_Task();

    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CycleCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CpiCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_ExceptionCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_SleepCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_LoadStoreCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_FoldCounter() );

    TEST_ASSERT_EQUAL_HEX32( 0x00000014u, SCB->SCR );
    TEST_ASSERT_EQUAL_HEX32( 0x20000000u, SCB->VTOR );
}

/* =========================== LOCAL FUNCTIONS ============================== */
