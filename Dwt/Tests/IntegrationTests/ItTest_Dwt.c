/**
 * \author Mr.Nobody
 * \file ItTest_Dwt.c
 * \ingroup Dwt
 * \brief Integration tests of Data Watchpoint and Trace Unit (DWT) module on target.
 *
 * Dwt module runs on the MCU (Cortex-M0+ core of STM32C0). Cortex-M0+ has no cycle counter and no profiling
 * counters, the module keeps the common interface: requests return DWT_REQUEST_ERROR, counters read 0, the other
 * functions have no effect. Tests verify on the target that the module behaves so while the core runs and that no
 * function accesses the missing DWT registers (an access is reported as HardFault by ItTarget_Dwt.c).
 *
 * No peripheral and no external wiring is needed.
 */

/* ============================= INCLUDES =================================== */
#include "unity.h"                          /* Unity testing framework        */
#include "IntegrationTesting.h"             /* Integration testing on target  */
#include "Dwt_Port.h"                       /* Module under test              */
/* ============================= TYPEDEFS =================================== */

/* ======================= FORWARD DECLARATIONS ============================= */

static void                 ItDwt_Wait         ( void );
static dwt_Config_t         ItDwt_Get_Config   ( dwt_FunctionState_t counterState );

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** Count of wait loop iterations */
#define IT_DWT_WAIT_LOOPS                   ( 1000u )

/** Value of an output parameter before the call - the module must not write it */
#define IT_DWT_NOT_WRITTEN                  ( 0xA5A5A5A5u )

/* ============================== MACROS ==================================== */

/* ========================== LOCAL VARIABLES =============================== */

/** Wait loop counter (volatile - loop is not optimized out) */
static volatile uint32_t    itDwt_WaitCnt;

/* ============================= TEST SETUP ================================= */

void setUp( void )
{
    itDwt_WaitCnt = 0u;
}


void tearDown( void )
{
    /* Every test case runs after system reset */
}

/* =============================== TESTS ==================================== */

/**
 * \brief   Initialization fails - no counter to configure.
 *
 * \details Requests the default configuration, initializes with all counters active and with DWT_NULL_PTR
 *          configuration.
 *
 * \par Expected results
 * - DWT_REQUEST_ERROR for every request.
 */
void It_Dwt_Init_NoCounters_ReturnsError( void )
{
    dwt_Config_t config = ItDwt_Get_Config( DWT_FUNCTION_ACTIVE );

    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_DefaultConfig( &config ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Init( &config ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Init( DWT_NULL_PTR ) );
}


/**
 * \brief   Counters read 0 while the core runs.
 *
 * \details Initialization request with all counters active, wait loop, reset of every counter, wait loop.
 *
 * \par Expected results
 * - Cycle, CPI, exception, sleep, load-store and fold counter read 0 before and after the reset.
 */
void It_Dwt_Get_Counters_AlwaysZero( void )
{
    dwt_Config_t config = ItDwt_Get_Config( DWT_FUNCTION_ACTIVE );

    (void)Dwt_Init( &config );
    ItDwt_Wait();

    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CycleCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CpiCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_ExceptionCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_SleepCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_LoadStoreCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_FoldCounter() );

    Dwt_Reset_CycleCounter();
    Dwt_Reset_CpiCounter();
    Dwt_Reset_ExceptionCounter();
    Dwt_Reset_SleepCounter();
    Dwt_Reset_LoadStoreCounter();
    Dwt_Reset_FoldCounter();
    ItDwt_Wait();

    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CycleCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CpiCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_ExceptionCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_SleepCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_LoadStoreCounter() );
    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_FoldCounter() );
}


/**
 * \brief   State, frequency and elapsed time are not available.
 *
 * \par Expected results
 * - DWT_REQUEST_ERROR for every request.
 * - Output parameters keep their value.
 */
void It_Dwt_Get_StateFrequencyTime_ReturnError( void )
{
    dwt_FunctionState_t state   = DWT_FUNCTION_ACTIVE;
    dwt_Frequency_Hz_t  freq    = IT_DWT_NOT_WRITTEN;
    dwt_Time_us_t       elapsed = IT_DWT_NOT_WRITTEN;

    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_State( &state ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_CycleFrequency( &freq ) );
    TEST_ASSERT_EQUAL( DWT_REQUEST_ERROR, Dwt_Get_ElapsedTime_us( 0u, &elapsed ) );

    TEST_ASSERT_EQUAL( DWT_FUNCTION_ACTIVE, state );
    TEST_ASSERT_EQUAL_UINT32( IT_DWT_NOT_WRITTEN, freq );
    TEST_ASSERT_EQUAL_UINT32( IT_DWT_NOT_WRITTEN, elapsed );
}


/**
 * \brief   Task and deinitialization have no effect.
 *
 * \par Expected results
 * - No fault, cycle counter reads 0.
 */
void It_Dwt_Deinit_Task_NoEffect( void )
{
    Dwt_Task();
    Dwt_Deinit();
    ItDwt_Wait();

    TEST_ASSERT_EQUAL_UINT32( 0u, Dwt_Get_CycleCounter() );
}

/* ============================ HELPER FUNCTIONS ============================ */

/** Busy wait loop of \ref IT_DWT_WAIT_LOOPS iterations */
static void ItDwt_Wait( void )
{
    for( itDwt_WaitCnt = 0u; IT_DWT_WAIT_LOOPS > itDwt_WaitCnt; itDwt_WaitCnt++ )
    {
        /* Wait */
    }
}


/** Returns configuration with the required state of every counter */
static dwt_Config_t ItDwt_Get_Config( dwt_FunctionState_t counterState )
{
    dwt_Config_t config;

    config.CycleCounterState     = counterState;
    config.CpiCounterState       = counterState;
    config.ExceptionCounterState = counterState;
    config.SleepCounterState     = counterState;
    config.LoadStoreCounterState = counterState;
    config.FoldCounterState      = counterState;

    return ( config );
}
