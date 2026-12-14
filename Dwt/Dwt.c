/**
 * \author Mr.Nobody
 * \file Dwt.c
 * \ingroup Dwt
 * \brief Data Watchpoint and Trace Unit (DWT) module implementation file.
 *
 * # STM32C0 (Cortex-M0+)
 * The DWT of Cortex-M0+ (ARMv6-M) provides only watchpoint comparators and the
 * PC sample register for the debugger. It has no cycle counter (DWT_CYCCNT) and
 * no profiling counters (CPI, exception, sleep, load-store and fold counters),
 * and the CMSIS core header of Cortex-M0+ defines no DWT registers.
 *
 * The module keeps the common public interface of all families: functions
 * returning a request state return \ref DWT_REQUEST_ERROR, counter getters
 * return 0 and the other functions have no effect. Time measurement on STM32C0
 * has to use SysTick or a timer.
 *
 */
/* ============================== INCLUDES ================================== */
#include "Dwt.h"                            /* Self include                   */
#include "Dwt_Port.h"                       /* Own port file include          */
#include "Dwt_Types.h"                      /* Module types definitions       */
/* ============================== TYPEDEFS ================================== */

/* ======================== FORWARD DECLARATIONS ============================ */

/* ========================== SYMBOLIC CONSTANTS ============================ */

/** Value of major version of SW module */
#define DWT_MAJOR_VERSION           ( 1u )

/** Value of minor version of SW module */
#define DWT_MINOR_VERSION           ( 1u )

/** Value of patch version of SW module */
#define DWT_PATCH_VERSION           ( 0u )

/** Value of counters which are not available (Cortex-M0+) */
#define DWT_COUNTER_NONE            ( 0u )

/* =============================== MACROS =================================== */

/* ========================== EXPORTED VARIABLES ============================ */

/* =========================== LOCAL VARIABLES ============================== */

/* ========================= EXPORTED FUNCTIONS ============================= */

/**
 * \brief Returns module SW version
 *
 * \return Module SW version
 */
dwt_ModuleVersion_t Dwt_Get_ModuleVersion( void )
{
    dwt_ModuleVersion_t retVersion;

    retVersion.Major = DWT_MAJOR_VERSION;
    retVersion.Minor = DWT_MINOR_VERSION;
    retVersion.Patch = DWT_PATCH_VERSION;

    return (retVersion);
}


/**
 * \brief Initializes module Dwt
 *
 * \note Cortex-M0+ has no cycle counter and no profiling counters.
 *
 * \param config [in]: Module configuration (not used)
 *
 * \return Always \ref DWT_REQUEST_ERROR on STM32C0
 */
dwt_RequestState_t Dwt_Init( dwt_Config_t * const config )
{
    (void)config;

    return ( DWT_REQUEST_ERROR );
}


/**
 * \brief Deinitializes module Dwt
 *
 * \note No effect on STM32C0 (Cortex-M0+).
 */
void Dwt_Deinit( void )
{
    return;
}


/**
 * \brief Main task of module Dwt
 *
 * The module has no periodic processing.
 */
void Dwt_Task( void )
{
    return;
}


/**
 * \brief Provides default configuration of module Dwt
 *
 * \note Cortex-M0+ has no counters to configure.
 *
 * \param config [out]: Module configuration (not written)
 *
 * \return Always \ref DWT_REQUEST_ERROR on STM32C0
 */
dwt_RequestState_t Dwt_Get_DefaultConfig( dwt_Config_t * const config )
{
    (void)config;

    return ( DWT_REQUEST_ERROR );
}


/**
 * \brief Resets cycle counter
 *
 * \note No effect on STM32C0 (no cycle counter).
 */
void Dwt_Reset_CycleCounter( void )
{
    return;
}


/**
 * \brief Returns value of cycle counter
 *
 * \return Always 0 on STM32C0 (no cycle counter)
 */
dwt_CounterValue_t Dwt_Get_CycleCounter( void )
{
    return ( DWT_COUNTER_NONE );
}


/**
 * \brief Returns state of cycle counter
 *
 * \param state [out]: State of cycle counter (not written)
 *
 * \return Always \ref DWT_REQUEST_ERROR on STM32C0
 */
dwt_RequestState_t Dwt_Get_State( dwt_FunctionState_t * const state )
{
    (void)state;

    return ( DWT_REQUEST_ERROR );
}


/**
 * \brief Returns frequency of cycle counter
 *
 * \param freq [out]: Frequency of cycle counter in Hz (not written)
 *
 * \return Always \ref DWT_REQUEST_ERROR on STM32C0
 */
dwt_RequestState_t Dwt_Get_CycleFrequency( dwt_Frequency_Hz_t * const freq )
{
    (void)freq;

    return ( DWT_REQUEST_ERROR );
}


/**
 * \brief Returns time elapsed since the given value of cycle counter
 *
 * \param startCycle [in]:  Value of cycle counter at the start (not used)
 * \param elapsed    [out]: Elapsed time in microseconds (not written)
 *
 * \return Always \ref DWT_REQUEST_ERROR on STM32C0
 */
dwt_RequestState_t Dwt_Get_ElapsedTime_us( dwt_CounterValue_t startCycle,
                                           dwt_Time_us_t * const elapsed )
{
    (void)startCycle;
    (void)elapsed;

    return ( DWT_REQUEST_ERROR );
}


/**
 * \brief Resets CPI counter
 *
 * \note No effect on STM32C0 (no CPI counter).
 */
void Dwt_Reset_CpiCounter( void )
{
    return;
}


/**
 * \brief Returns value of CPI counter
 *
 * \return Always 0 on STM32C0 (no CPI counter)
 */
dwt_CounterValue_t Dwt_Get_CpiCounter( void )
{
    return ( DWT_COUNTER_NONE );
}


/**
 * \brief Resets exception overhead counter
 *
 * \note No effect on STM32C0 (no exception overhead counter).
 */
void Dwt_Reset_ExceptionCounter( void )
{
    return;
}


/**
 * \brief Returns value of exception overhead counter
 *
 * \return Always 0 on STM32C0 (no exception overhead counter)
 */
dwt_CounterValue_t Dwt_Get_ExceptionCounter( void )
{
    return ( DWT_COUNTER_NONE );
}


/**
 * \brief Resets sleep overhead counter
 *
 * \note No effect on STM32C0 (no sleep overhead counter).
 */
void Dwt_Reset_SleepCounter( void )
{
    return;
}


/**
 * \brief Returns value of sleep overhead counter
 *
 * \return Always 0 on STM32C0 (no sleep overhead counter)
 */
dwt_CounterValue_t Dwt_Get_SleepCounter( void )
{
    return ( DWT_COUNTER_NONE );
}


/**
 * \brief Resets load-store counter
 *
 * \note No effect on STM32C0 (no load-store counter).
 */
void Dwt_Reset_LoadStoreCounter( void )
{
    return;
}


/**
 * \brief Returns value of load-store counter
 *
 * \return Always 0 on STM32C0 (no load-store counter)
 */
dwt_CounterValue_t Dwt_Get_LoadStoreCounter( void )
{
    return ( DWT_COUNTER_NONE );
}


/**
 * \brief Resets fold counter
 *
 * \note No effect on STM32C0 (no fold counter).
 */
void Dwt_Reset_FoldCounter( void )
{
    return;
}


/**
 * \brief Returns value of fold counter
 *
 * \return Always 0 on STM32C0 (no fold counter)
 */
dwt_CounterValue_t Dwt_Get_FoldCounter( void )
{
    return ( DWT_COUNTER_NONE );
}

/* =========================== LOCAL FUNCTIONS ============================== */

/* =========================== INTERRUPT HANDLERS =========================== */

/* ================================ TASKS =================================== */
