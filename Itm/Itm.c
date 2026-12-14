/**
 * \author Mr.Nobody
 * \file Itm.c
 * \ingroup Itm
 * \brief Instrumentation Trace Macrocell (ITM) module implementation file.
 *
 * # STM32C0 (Cortex-M0+)
 * Cortex-M0+ (ARMv6-M) has no Instrumentation Trace Macrocell, no Trace Port
 * Interface Unit and no Serial Wire Output - the CMSIS core header of
 * Cortex-M0+ defines no ITM / TPI registers.
 *
 * The module keeps the common public interface of all families: functions
 * returning a request state return \ref ITM_REQUEST_ERROR, state getters return
 * \ref ITM_FLAG_INACTIVE and the other functions (including transmit) have no
 * effect, so the application is never blocked. Debug output on STM32C0 has to
 * use another channel (e.g. RTT or USART).
 *
 */
/* ============================== INCLUDES ================================== */
#include "Itm.h"                            /* Self include                   */
#include "Itm_Port.h"                       /* Own port file include          */
#include "Itm_Types.h"                      /* Module types definitions       */
/* ============================== TYPEDEFS ================================== */

/* ======================== FORWARD DECLARATIONS ============================ */

/* ========================== SYMBOLIC CONSTANTS ============================ */

/** Value of major version of SW module */
#define ITM_MAJOR_VERSION           ( 1u )

/** Value of minor version of SW module */
#define ITM_MINOR_VERSION           ( 0u )

/** Value of patch version of SW module */
#define ITM_PATCH_VERSION           ( 0u )

/* =============================== MACROS =================================== */

/* ========================== EXPORTED VARIABLES ============================ */

/* =========================== LOCAL VARIABLES ============================== */

/* ========================= EXPORTED FUNCTIONS ============================= */

/**
 * \brief Returns module SW version
 *
 * \return Module SW version
 */
itm_ModuleVersion_t Itm_Get_ModuleVersion( void )
{
    itm_ModuleVersion_t retVersion;

    retVersion.Major = ITM_MAJOR_VERSION;
    retVersion.Minor = ITM_MINOR_VERSION;
    retVersion.Patch = ITM_PATCH_VERSION;

    return (retVersion);
}


/**
 * \brief Initializes module Itm
 *
 * \note Cortex-M0+ has no ITM.
 *
 * \param itmConfig [in]: Module configuration (not used)
 *
 * \return Always \ref ITM_REQUEST_ERROR on STM32C0
 */
itm_RequestState_t Itm_Init( itm_Config_t * const itmConfig )
{
    (void)itmConfig;

    return ( ITM_REQUEST_ERROR );
}


/**
 * \brief Deinitializes module Itm
 *
 * \note No effect on STM32C0 (Cortex-M0+).
 */
void Itm_Deinit( void )
{
    return;
}


/**
 * \brief Provides default configuration of module Itm
 *
 * \param itmConfig [out]: Module configuration (not written)
 *
 * \return Always \ref ITM_REQUEST_ERROR on STM32C0
 */
itm_RequestState_t Itm_Get_DefaultConfig( itm_Config_t * const itmConfig )
{
    (void)itmConfig;

    return ( ITM_REQUEST_ERROR );
}


/**
 * \brief Enables ITM stimulus port
 *
 * \param portId [in]: Stimulus port identification (not used)
 *
 * \return Always \ref ITM_REQUEST_ERROR on STM32C0
 */
itm_RequestState_t Itm_PortEnable( itm_Port_t portId )
{
    (void)portId;

    return ( ITM_REQUEST_ERROR );
}


/**
 * \brief Disables ITM stimulus port
 *
 * \param portId [in]: Stimulus port identification (not used)
 *
 * \return Always \ref ITM_REQUEST_ERROR on STM32C0
 */
itm_RequestState_t Itm_PortDisable( itm_Port_t portId )
{
    (void)portId;

    return ( ITM_REQUEST_ERROR );
}


/**
 * \brief Enables timestamps of ITM packets
 *
 * \note No effect on STM32C0 (Cortex-M0+).
 */
void Itm_Set_TimestampEnable( void )
{
    return;
}


/**
 * \brief Disables timestamps of ITM packets
 *
 * \note No effect on STM32C0 (Cortex-M0+).
 */
void Itm_Set_TimestampDisable( void )
{
    return;
}


/**
 * \brief Enables synchronization packets
 *
 * \note No effect on STM32C0 (Cortex-M0+).
 */
void Itm_Set_SyncEnable( void )
{
    return;
}


/**
 * \brief Disables synchronization packets
 *
 * \note No effect on STM32C0 (Cortex-M0+).
 */
void Itm_Set_SyncDisable( void )
{
    return;
}


/**
 * \brief Transmits 8-bit data through stimulus port
 *
 * \note No effect on STM32C0 (Cortex-M0+), returns immediately.
 *
 * \param itmPort [in]: Stimulus port identification (not used)
 * \param data    [in]: Data to transmit (not used)
 */
void Itm_Transmit_8b( itm_Port_t itmPort, uint8_t data )
{
    (void)itmPort;
    (void)data;

    return;
}


/**
 * \brief Transmits 16-bit data through stimulus port
 *
 * \note No effect on STM32C0 (Cortex-M0+), returns immediately.
 *
 * \param itmPort [in]: Stimulus port identification (not used)
 * \param data    [in]: Data to transmit (not used)
 */
void Itm_Transmit_16b( itm_Port_t itmPort, uint16_t data )
{
    (void)itmPort;
    (void)data;

    return;
}


/**
 * \brief Transmits 32-bit data through stimulus port
 *
 * \note No effect on STM32C0 (Cortex-M0+), returns immediately.
 *
 * \param itmPort [in]: Stimulus port identification (not used)
 * \param data    [in]: Data to transmit (not used)
 */
void Itm_Transmit_32b( itm_Port_t itmPort, uint32_t data )
{
    (void)itmPort;
    (void)data;

    return;
}


/**
 * \brief Returns transmit state of stimulus port (port enabled and ITM active)
 *
 * \param itmPort [in]: Stimulus port identification (not used)
 *
 * \return Always \ref ITM_FLAG_INACTIVE on STM32C0
 */
itm_FlagState_t Itm_Get_TransmitState( itm_Port_t itmPort )
{
    (void)itmPort;

    return ( ITM_FLAG_INACTIVE );
}


/**
 * \brief Returns busy state of ITM
 *
 * \return Always \ref ITM_FLAG_INACTIVE on STM32C0
 */
itm_FlagState_t Itm_Get_BusyState( void )
{
    return ( ITM_FLAG_INACTIVE );
}

/* =========================== LOCAL FUNCTIONS ============================== */

/* =========================== INTERRUPT HANDLERS =========================== */

/* ================================ TASKS =================================== */
