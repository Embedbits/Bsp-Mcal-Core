/**
 * \author Mr.Nobody
 * \file CoreSync.c
 * \ingroup CoreSync
 * \brief Start synchronization of the cores (CoreSync) module implementation file.
 *
 * The system core initializes the MCU (supply, clocks) and signals the end by
 * \ref CoreSync_Set_SystemReady, the other cores wait for it in
 * \ref CoreSync_Wait_SystemReady. The interface is the same for all MCU
 * families, the implementation belongs to the family.
 *
 * # STM32H7
 * HSEM semaphore 0 is the signal: the system core locks it and keeps it, the
 * other core waits until it is locked. Semaphore 0 is reserved for the module,
 * the firmwares use the semaphores from 1.
 */
/* ============================== INCLUDES ================================== */
#include "CoreSync.h"                       /* Self include                   */
#include "CoreSync_Port.h"                  /* Own port file include          */
#include "CoreSync_Types.h"                 /* Module types definitions       */
#include "Hsem_Port.h"                      /* HSEM module public interface   */
/* ============================== TYPEDEFS =================================== */

/* ======================== FORWARD DECLARATIONS ============================ */

/* ========================== SYMBOLIC CONSTANTS ============================ */

/** Value of major version of SW module */
#define CORESYNC_MAJOR_VERSION          ( 1u )

/** Value of minor version of SW module */
#define CORESYNC_MINOR_VERSION          ( 0u )

/** Value of patch version of SW module */
#define CORESYNC_PATCH_VERSION          ( 0u )

/** Semaphore locked by the system core when the supply and the clocks are configured */
#define CORESYNC_HSEM_SYSTEM_READY      ( HSEM_SEMAPHORE_0 )

/** Process of the system core which holds the semaphore */
#define CORESYNC_HSEM_PROCESS           ( 0u )

/* =============================== MACROS =================================== */

/* ========================== EXPORTED VARIABLES ============================ */

/* =========================== LOCAL VARIABLES ============================== */

/* ========================= EXPORTED FUNCTIONS ============================= */

/**
 * \brief Returns module SW version
 *
 * \return Module SW version
 */
coreSync_ModuleVersion_t CoreSync_Get_ModuleVersion( void )
{
    coreSync_ModuleVersion_t retVersion;

    retVersion.Major = CORESYNC_MAJOR_VERSION;
    retVersion.Minor = CORESYNC_MINOR_VERSION;
    retVersion.Patch = CORESYNC_PATCH_VERSION;

    return (retVersion);
}


/**
 * \brief Signals the end of the system initialization to the waiting cores.
 *
 * Called once after reset by the system core when the supply and the clocks are configured.
 *
 * \return \ref CORESYNC_REQUEST_OK if the waiting cores are released. Otherwise returns
 *         \ref CORESYNC_REQUEST_ERROR (also when the semaphore is already locked).
 */
coreSync_RequestState_t CoreSync_Set_SystemReady( void )
{
    coreSync_RequestState_t retState  = CORESYNC_REQUEST_ERROR;
    hsem_RequestState_t     hsemState = HSEM_REQUEST_ERROR;
    hsem_Config_t           hsemConfig;

    (void)Hsem_Get_DefaultConfig( &hsemConfig );
    hsemState = Hsem_Init( &hsemConfig );

    if( HSEM_REQUEST_OK == hsemState )
    {
        hsemState = Hsem_Set_Lock( CORESYNC_HSEM_SYSTEM_READY, CORESYNC_HSEM_PROCESS );
    }
    else
    {
        /* Previous step failed */
    }

    if( HSEM_REQUEST_OK == hsemState )
    {
        retState = CORESYNC_REQUEST_OK;
    }
    else
    {
        retState = CORESYNC_REQUEST_ERROR;
    }

    return ( retState );
}


/**
 * \brief Waits until the system core signals the end of the system initialization.
 *
 * \note The wait has no time limit (decided 2026-11-01): without the supply and the clocks configured by the
 *       system core the waiting core can not run, a limit would also break a halt of the system core in a debugger.
 */
void CoreSync_Wait_SystemReady( void )
{
    hsem_Config_t hsemConfig;

    (void)Hsem_Get_DefaultConfig( &hsemConfig );
    (void)Hsem_Init( &hsemConfig );

    for( hsem_Owner_t holder = { .Locked = HSEM_FLAG_INACTIVE, .Core = HSEM_CORE_NONE, .Process = 0u };
         HSEM_FLAG_ACTIVE != holder.Locked;
         (void)Hsem_Get_Owner( CORESYNC_HSEM_SYSTEM_READY, &holder ) )
    {
        /* Waiting for the system core */
    }
}

/* =========================== LOCAL FUNCTIONS ============================== */
