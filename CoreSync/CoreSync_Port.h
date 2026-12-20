/**
 * \author Mr.Nobody
 * \file CoreSync_Port.h
 * \ingroup CoreSync
 * \brief Start synchronization of the cores (CoreSync) module public functionality
 *
 * This file contains all available public functionality, any other files shall
 * not used outside of the module.
 *
 */

#ifndef CORESYNC_CORESYNC_PORT_H
#define CORESYNC_CORESYNC_PORT_H

#ifdef __cplusplus
extern "C" {
#endif

/* ============================== INCLUDES ================================== */
#include "CoreSync_Types.h"                 /* Module types definition        */
/* ============================== TYPEDEFS ================================== */

/* ========================== SYMBOLIC CONSTANTS ============================ */

/* ========================== EXPORTED MACROS =============================== */

/* ========================== EXPORTED VARIABLES ============================ */

/* ========================= EXPORTED FUNCTIONS ============================= */

coreSync_ModuleVersion_t    CoreSync_Get_ModuleVersion      ( void );

coreSync_RequestState_t     CoreSync_Set_SystemReady        ( void );
void                        CoreSync_Wait_SystemReady       ( void );

#ifdef __cplusplus
}
#endif

#endif /* CORESYNC_CORESYNC_PORT_H */
