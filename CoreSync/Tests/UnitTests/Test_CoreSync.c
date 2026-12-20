/**
 * \author Mr.Nobody
 * \file Test_CoreSync.c
 * \ingroup CoreSync
 * \brief Unit tests of start synchronization of the cores (CoreSync) module.
 *
 * CoreSync.c is compiled unchanged, the Hsem module is replaced by a mock.
 */

/* ============================= INCLUDES =================================== */
#include "unity.h"                          /* Unity testing framework        */
#include "MockHsem_Port.h"                  /* Mock of HSEM module            */
#include "CoreSync_Port.h"                  /* Module under test              */
/* ============================= TYPEDEFS =================================== */

/* ======================= FORWARD DECLARATIONS ============================= */

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** Semaphore reserved for the start synchronization */
#define UT_CORESYNC_SEMAPHORE               ( HSEM_SEMAPHORE_0 )

/** Process which locks the semaphore */
#define UT_CORESYNC_PROCESS                 ( 0u )

/** Interrupt priority of the default configuration, identifies the configuration given to Hsem_Init() */
#define UT_CORESYNC_IRQ_PRIO                ( 5u )

/** Count of the reads of the semaphore before it is locked */
#define UT_CORESYNC_READ_CNT                ( 4u )

/* ========================== LOCAL VARIABLES =============================== */

/** Default configuration returned by the mock */
static hsem_Config_t ut_DefaultConfig = { .ReleaseCallback = HSEM_NULL_PTR, .IrqPriority = UT_CORESYNC_IRQ_PRIO };

/** Holders returned by the mock, one per read of the semaphore */
static hsem_Owner_t ut_Holder[ UT_CORESYNC_READ_CNT ];

/* ============================ TEST FIXTURE ================================ */

void setUp( void )
{
    for( uint32_t readIdx = 0u; UT_CORESYNC_READ_CNT > readIdx; readIdx++ )
    {
        ut_Holder[ readIdx ] = (hsem_Owner_t){ .Locked = HSEM_FLAG_INACTIVE, .Core = HSEM_CORE_NONE, .Process = 0u };
    }

    ut_Holder[ UT_CORESYNC_READ_CNT - 1u ].Locked = HSEM_FLAG_ACTIVE;
    ut_Holder[ UT_CORESYNC_READ_CNT - 1u ].Core   = HSEM_CORE_CM7;
}


void tearDown( void )
{
}


/** \brief Expects the initialization of the Hsem module with the default configuration */
static void Expect_HsemInit( hsem_RequestState_t initState )
{
    Hsem_Get_DefaultConfig_ExpectAnyArgsAndReturn( HSEM_REQUEST_OK );
    Hsem_Get_DefaultConfig_ReturnThruPtr_hsemConfig( &ut_DefaultConfig );
    Hsem_Init_ExpectAndReturn( &ut_DefaultConfig, initState );
}

/* ========================== MODULE VERSION ================================ */

/**
 * \brief   CoreSync_Get_ModuleVersion() returns version of the module.
 *
 * \par Expected results
 * - Version is 1.0.0.
 */
void Ut_CoreSync_Get_ModuleVersion_ReturnsVersion( void )
{
    coreSync_ModuleVersion_t version = CoreSync_Get_ModuleVersion();

    TEST_ASSERT_EQUAL_UINT8( 1u, version.Major );
    TEST_ASSERT_EQUAL_UINT8( 0u, version.Minor );
    TEST_ASSERT_EQUAL_UINT8( 0u, version.Patch );
}

/* ============================ SYSTEM READY ================================ */

/**
 * \brief   CoreSync_Set_SystemReady() locks the reserved semaphore.
 *
 * \par Expected results
 * - Hsem is initialized with its default configuration, then semaphore 0 is locked by process 0.
 * - CORESYNC_REQUEST_OK is returned.
 */
void Ut_CoreSync_Set_SystemReady_LocksSemaphore( void )
{
    Expect_HsemInit( HSEM_REQUEST_OK );
    Hsem_Set_Lock_ExpectAndReturn( UT_CORESYNC_SEMAPHORE, UT_CORESYNC_PROCESS, HSEM_REQUEST_OK );

    TEST_ASSERT_EQUAL( CORESYNC_REQUEST_OK, CoreSync_Set_SystemReady() );
}


/**
 * \brief   CoreSync_Set_SystemReady() reports a failed initialization of the Hsem module.
 *
 * \par Expected results
 * - The semaphore is not locked (no call of Hsem_Set_Lock()).
 * - CORESYNC_REQUEST_ERROR is returned.
 */
void Ut_CoreSync_Set_SystemReady_InitFails_ReturnsError( void )
{
    Expect_HsemInit( HSEM_REQUEST_ERROR );

    TEST_ASSERT_EQUAL( CORESYNC_REQUEST_ERROR, CoreSync_Set_SystemReady() );
}


/**
 * \brief   CoreSync_Set_SystemReady() reports a semaphore which is already locked.
 *
 * \par Expected results
 * - CORESYNC_REQUEST_ERROR is returned when Hsem_Set_Lock() returns HSEM_REQUEST_BUSY.
 */
void Ut_CoreSync_Set_SystemReady_SemaphoreLocked_ReturnsError( void )
{
    Expect_HsemInit( HSEM_REQUEST_OK );
    Hsem_Set_Lock_ExpectAndReturn( UT_CORESYNC_SEMAPHORE, UT_CORESYNC_PROCESS, HSEM_REQUEST_BUSY );

    TEST_ASSERT_EQUAL( CORESYNC_REQUEST_ERROR, CoreSync_Set_SystemReady() );
}

/* ================================ WAIT ==================================== */

/**
 * \brief   CoreSync_Wait_SystemReady() waits until the reserved semaphore is locked.
 *
 * \par Expected results
 * - Semaphore 0 is read until its holder is reported as locked, then the function returns
 *   (strict mock: one read less or more fails the test).
 */
void Ut_CoreSync_Wait_SystemReady_ReturnsWhenLocked( void )
{
    Expect_HsemInit( HSEM_REQUEST_OK );

    for( uint32_t readIdx = 0u; UT_CORESYNC_READ_CNT > readIdx; readIdx++ )
    {
        Hsem_Get_Owner_ExpectAndReturn( UT_CORESYNC_SEMAPHORE, HSEM_NULL_PTR, HSEM_REQUEST_OK );
        Hsem_Get_Owner_IgnoreArg_holder();
        Hsem_Get_Owner_ReturnThruPtr_holder( &ut_Holder[ readIdx ] );
    }

    CoreSync_Wait_SystemReady();
}


/**
 * \brief   CoreSync_Wait_SystemReady() does not take a failed read as the signal.
 *
 * \par Expected results
 * - The read which returns an error is repeated, the function returns after the semaphore is reported as locked.
 */
void Ut_CoreSync_Wait_SystemReady_ReadFails_WaitContinues( void )
{
    Expect_HsemInit( HSEM_REQUEST_OK );

    Hsem_Get_Owner_ExpectAndReturn( UT_CORESYNC_SEMAPHORE, HSEM_NULL_PTR, HSEM_REQUEST_ERROR );
    Hsem_Get_Owner_IgnoreArg_holder();

    Hsem_Get_Owner_ExpectAndReturn( UT_CORESYNC_SEMAPHORE, HSEM_NULL_PTR, HSEM_REQUEST_OK );
    Hsem_Get_Owner_IgnoreArg_holder();
    Hsem_Get_Owner_ReturnThruPtr_holder( &ut_Holder[ UT_CORESYNC_READ_CNT - 1u ] );

    CoreSync_Wait_SystemReady();
}
