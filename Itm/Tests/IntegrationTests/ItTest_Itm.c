/**
 * \author Mr.Nobody
 * \file ItTest_Itm.c
 * \ingroup Itm
 * \brief Integration tests of Instrumentation Trace Macrocell (ITM) module on target.
 *
 * Itm module runs on the MCU (Cortex-M0+ core of STM32C0). Cortex-M0+ has no ITM, no TPIU and no SWO, the module
 * keeps the common interface: requests return ITM_REQUEST_ERROR, states read ITM_FLAG_INACTIVE, the other functions
 * (including transmit) have no effect and return at once. Tests verify on the target that the module behaves so, that
 * transmit never blocks the application (a blocked test case ends by the case timeout) and that no function accesses
 * the missing ITM registers (an access is reported as HardFault by ItTarget_Itm.c).
 *
 * No peripheral and no external wiring is needed.
 */

/* ============================= INCLUDES =================================== */
#include "unity.h"                          /* Unity testing framework        */
#include "IntegrationTesting.h"             /* Integration testing on target  */
#include "Itm_Port.h"                       /* Module under test              */
/* ============================= TYPEDEFS =================================== */

/* ======================= FORWARD DECLARATIONS ============================= */

static itm_Config_t         ItItm_Get_Config   ( itm_Port_t portId );

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** Stimulus port used by tests */
#define IT_ITM_PORT                         ( ITM_PORT_0 )

/** Count of words transmitted by tests (more than the FIFO of an ITM would take without draining) */
#define IT_ITM_WORD_CNT                     ( 16u )

/** SWO clock of the configuration of the tests [Hz] */
#define IT_ITM_SWO_CLK_HZ                   ( 2000000u )

/* ============================== MACROS ==================================== */

/* ========================== LOCAL VARIABLES =============================== */

/* ============================= TEST SETUP ================================= */

void setUp( void )
{
}


void tearDown( void )
{
    /* Every test case runs after system reset */
}

/* =============================== TESTS ==================================== */

/**
 * \brief   Initialization fails - no ITM to configure.
 *
 * \details Requests the default configuration and initializes with a valid configuration of port 0.
 *
 * \par Expected results
 * - ITM_REQUEST_ERROR for every request.
 * - Port 0 not ready (ITM_FLAG_INACTIVE).
 */
void It_Itm_Init_NoItm_ReturnsError( void )
{
    itm_Config_t config = ItItm_Get_Config( IT_ITM_PORT );

    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_Get_DefaultConfig( &config ) );
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_Init( &config ) );

    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_TransmitState( IT_ITM_PORT ) );
}


/**
 * \brief   Enable and disable of a port fail, the port stays not ready.
 *
 * \par Expected results
 * - ITM_REQUEST_ERROR for Itm_PortEnable() and Itm_PortDisable().
 * - Port 1 not ready after both requests.
 */
void It_Itm_PortEnable_PortDisable_ReturnError( void )
{
    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_PortEnable( ITM_PORT_1 ) );
    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_TransmitState( ITM_PORT_1 ) );

    TEST_ASSERT_EQUAL( ITM_REQUEST_ERROR, Itm_PortDisable( ITM_PORT_1 ) );
    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_TransmitState( ITM_PORT_1 ) );
}


/**
 * \brief   Transmission returns at once without effect.
 *
 * \details Initialization request of port 0, transmits 16 words of 8, 16 and 32 bits.
 *
 * \par Expected results
 * - Transmission returns (no wait for a FIFO).
 * - ITM is not busy, port 0 not ready.
 */
void It_Itm_Transmit_NoItm_ReturnsWithoutEffect( void )
{
    itm_Config_t config = ItItm_Get_Config( IT_ITM_PORT );

    (void)Itm_Init( &config );

    for( uint32_t wordIdx = 0u; IT_ITM_WORD_CNT > wordIdx; wordIdx++ )
    {
        Itm_Transmit_8b( IT_ITM_PORT, (uint8_t)wordIdx );
        Itm_Transmit_16b( IT_ITM_PORT, (uint16_t)wordIdx );
        Itm_Transmit_32b( IT_ITM_PORT, wordIdx );
    }

    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_BusyState() );
    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_TransmitState( IT_ITM_PORT ) );
}


/**
 * \brief   Timestamp, synchronization and deinitialization have no effect.
 *
 * \par Expected results
 * - No fault, ITM is not busy, port 0 not ready.
 */
void It_Itm_Set_TimestampSync_Deinit_NoEffect( void )
{
    Itm_Set_TimestampEnable();
    Itm_Set_SyncEnable();
    Itm_Set_TimestampDisable();
    Itm_Set_SyncDisable();
    Itm_Deinit();

    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_BusyState() );
    TEST_ASSERT_EQUAL( ITM_FLAG_INACTIVE, Itm_Get_TransmitState( IT_ITM_PORT ) );
}

/* ============================ HELPER FUNCTIONS ============================ */

/** Returns a valid configuration of the given port (timestamp and synchronization active) */
static itm_Config_t ItItm_Get_Config( itm_Port_t portId )
{
    itm_Config_t config;

    config.PortId         = portId;
    config.TimestampState = ITM_FUNCTION_ACTIVE;
    config.SyncState      = ITM_FUNCTION_ACTIVE;
    config.SwoClk         = IT_ITM_SWO_CLK_HZ;

    return ( config );
}
