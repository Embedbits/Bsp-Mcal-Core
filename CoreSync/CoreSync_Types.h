/**
 * \author Mr.Nobody
 * \defgroup CoreSync CoreSync
 * \file CoreSync_Types.h
 * \ingroup CoreSync
 * \brief Start synchronization of the cores (CoreSync) module global types definition
 *
 * This file contains the types definitions used across the module and are
 * available for other modules through Port file.
 *
 */

#ifndef CORESYNC_CORESYNC_TYPES_H
#define CORESYNC_CORESYNC_TYPES_H
/* ============================== INCLUDES ================================== */
#include "stdint.h"                         /* Module types definition        */
/* ========================== SYMBOLIC CONSTANTS ============================ */

/* ========================== EXPORTED MACROS =============================== */

/* ============================== TYPEDEFS ================================== */

/** \brief Type signaling major version of SW module */
typedef uint8_t coreSync_MajorVersion_t;


/** \brief Type signaling minor version of SW module */
typedef uint8_t coreSync_MinorVersion_t;


/** \brief Type signaling patch version of SW module */
typedef uint8_t coreSync_PatchVersion_t;


/** \brief Type signaling actual version of SW module */
typedef struct
{
    coreSync_MajorVersion_t Major; /**< Major version */
    coreSync_MinorVersion_t Minor; /**< Minor version */
    coreSync_PatchVersion_t Patch; /**< Patch version */
}   coreSync_ModuleVersion_t;


/** Function request status enumeration */
typedef enum
{
    CORESYNC_REQUEST_ERROR = 0u, /**< Request was not processed */
    CORESYNC_REQUEST_OK          /**< Request was processed     */
}   coreSync_RequestState_t;

/* ========================== EXPORTED VARIABLES ============================ */

/* ========================= EXPORTED FUNCTIONS ============================= */


#endif /* CORESYNC_CORESYNC_TYPES_H */
