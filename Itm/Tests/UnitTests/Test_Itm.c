/**
 * \author Mr.Nobody
 * \file Test_Itm.c
 * \ingroup Itm
 * \brief Unit tests of Instrumentation Trace Macrocell (ITM) module.
 *
 * STM32C0 (Cortex-M0+) has no ITM, TPIU and SWO - Itm.c keeps the common public
 * interface without hardware access. Tests verify the defined results of all
 * functions (error, inactive flags, no effect) and that no core register is
 * written (SCB area emulated by RegMem).
 */

/* ============================= INCLUDES =================================== */
#include "unity.h"                          /* Unity testing framework        */
#include "RegMem.h"                         /* Register memory emulation      */
#include "Itm_Port.h"                       /* Module under test              */
#include "Stm32.h"                          /* SCB registers                  */
/* ============================= TYPEDEFS =================================== */

/* ======================= FORWARD DECLARATIONS ============================= */

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** SWO clock of the configuration of the tests */
#define UT_ITM_SWO_CLK_HZ                   ( 2000000u )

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
 * \brief   Itm_Get_ModuleVersion() returns version of the module.
 *
 * \par Expected results
 * - Version is 1.0.0.
 */
void Ut_Itm_Get_ModuleVersion_ReturnsVersion( void )
{
    itm_ModuleVersion_t version = Itm_Get_ModuleVersion();

    TEST_ASSERT_EQUAL_UINT8( 1u, version.Major );
    TEST_ASSERT_EQUAL_UINT8( 0u, version.Minor );
    TEST_ASSERT_EQUAL_UINT8( 0u, version.Patch );
}


/**
 * \brief   Itm_Init() and Itm_Get_DefaultConfig() return error (no ITM on Cortex-M0+).
 *
 * \details Calls both functions with a configuration and with ITM_NULL_PTR.
 *
 * \par Expected results
 * - ITM_REQUEST_ERROR in all cases, the configuration is not written.
 */
void Ut_Itm_Init_GetDefaultConfig_NotSupported_ReturnError( void )
{
    itm_Config_t config =
    {
        .PortId         = ITM_PORT_0,
        .TimestampState = ITM_FUNCTION_ACTIVE,
        .SyncState      = ITM_FUNCTION_ACTIVE,
        .SwoClk         = UT_ITM_SWO_CLK_HZ
    };

    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_Init( &config ) );
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_Init( ITM_NULL_PTR ) );
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_Get_DefaultConfig( &config ) );
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_Get_DefaultConfig( ITM_NULL_PTR ) );

    TEST_ASSERT_EQUAL( ITM_FUNCTION_ACTIVE, config.TimestampState );
    TEST_ASSERT_EQUAL_UINT32( UT_ITM_SWO_CLK_HZ, config.SwoClk );
}


/**
 * \brief   Port enable / disable return error.
 *
 * \par Expected results
 * - ITM_REQUEST_ERROR for port 0.
 */
void Ut_Itm_PortEnableDisable_NotSupported_ReturnError( void )
{
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_PortEnable( ITM_PORT_0 ) );
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_PortDisable( ITM_PORT_0 ) );
}


/**
 * \brief   Transmit and configuration functions have no effect, state getters are inactive.
 *
 * \details SCB registers are preset, all void functions are called, then the state
 *          getters.
 *
 * \par Expected results
 * - Transmit state and busy state are ITM_FLAG_INACTIVE.
 * - SCB registers keep the preset values (no core register access).
 */
void Ut_Itm_Transmit_NotSupported_NoEffectInactiveState( void )
{
    SCB->SCR  = 0x00000014u;
    SCB->VTOR = 0x20000000u;

    Itm_Set_TimestampEnable();
    Itm_Set_TimestampDisable();
    Itm_Set_SyncEnable();
    Itm_Set_SyncDisable();
    Itm_Transmit_8b ( ITM_PORT_0, 0x5Au );
    Itm_Transmit_16b( ITM_PORT_0, 0x5A5Au );
    Itm_Transmit_32b( ITM_PORT_0, 0x5A5A5A5Au );
    Itm_Deinit();

    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_TransmitState( ITM_PORT_0 ) );
    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_BusyState() );

    TEST_ASSERT_EQUAL_HEX32( 0x00000014u, SCB->SCR );
    TEST_ASSERT_EQUAL_HEX32( 0x20000000u, SCB->VTOR );
}

/* =========================== LOCAL FUNCTIONS ============================== */
