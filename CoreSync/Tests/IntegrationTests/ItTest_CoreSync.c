/**
 * \author Mr.Nobody
 * \file ItTest_CoreSync.c
 * \ingroup CoreSync
 * \brief Integration tests of start synchronization of the cores (CoreSync) module on target.
 *
 * CoreSync module runs on the MCU with the real HSEM. Every test case starts after a system reset, the semaphore of
 * the module is free (single-core MCU, project of one core) or it is already locked by the Startup of the system core
 * (project of both cores) - the tests which need a free semaphore are ignored then.
 *
 * No external wiring is needed.
 */

/* ============================= INCLUDES =================================== */
#include "unity.h"                          /* Unity testing framework        */
#include "IntegrationTesting.h"             /* Integration testing on target  */
#include "CoreSync_Port.h"                  /* Module under test              */
#include "Hsem_Port.h"                      /* State of the semaphore         */
#include "Stm32.h"                          /* Availability of the HSEM       */
/* ============================= TYPEDEFS =================================== */

/* ======================= FORWARD DECLARATIONS ============================= */

/* ========================= SYMBOLIC CONSTANTS ============================= */

/** Semaphore reserved for the start synchronization */
#define IT_CORESYNC_SEMAPHORE               ( HSEM_SEMAPHORE_0 )

/** Reason of an ignored test on an MCU without the HSEM */
#define IT_CORESYNC_NO_HSEM                 "MCU without HSEM"

/** Reason of an ignored test in a project of both cores */
#define IT_CORESYNC_LOCKED                  "Semaphore is locked by the Startup of the system core"

/* ============================== MACROS ==================================== */

/* ========================== LOCAL VARIABLES =============================== */

/* ============================= TEST SETUP ================================= */

void setUp( void )
{
#if defined(HSEM)
    hsem_Config_t hsemConfig;

    TEST_ASSERT_EQUAL( HSEM_REQUEST_OK, Hsem_Get_DefaultConfig( &hsemConfig ) );
    TEST_ASSERT_EQUAL( HSEM_REQUEST_OK, Hsem_Init( &hsemConfig ) );
#else
    /* No semaphore to read */
#endif
}


void tearDown( void )
{
}


#if defined(HSEM)
/** \brief Returns the holder of the semaphore of the module */
static hsem_Owner_t itCoreSync_Get_Holder( void )
{
    hsem_Owner_t holder = { .Locked = HSEM_FLAG_INACTIVE, .Core = HSEM_CORE_NONE, .Process = 0u };

    TEST_ASSERT_EQUAL( HSEM_REQUEST_OK, Hsem_Get_Owner( IT_CORESYNC_SEMAPHORE, &holder ) );

    return ( holder );
}
#endif

/* =============================== TESTS ==================================== */

/**
 * \brief   The system core signals the end of the system initialization.
 *
 * \par Expected results
 * - CORESYNC_REQUEST_OK is returned and the semaphore of the module is locked.
 */
void It_CoreSync_Set_SystemReady_LocksSemaphore( void )
{
#if defined(HSEM)
    hsem_Owner_t holder = itCoreSync_Get_Holder();

    if( HSEM_FLAG_ACTIVE == holder.Locked )
    {
        TEST_IGNORE_MESSAGE( IT_CORESYNC_LOCKED );
    }
    else
    {
        TEST_ASSERT_EQUAL( CORESYNC_REQUEST_OK, CoreSync_Set_SystemReady() );

        holder = itCoreSync_Get_Holder();

        TEST_ASSERT_EQUAL( HSEM_FLAG_ACTIVE, holder.Locked );
    }
#else
    TEST_IGNORE_MESSAGE( IT_CORESYNC_NO_HSEM );
#endif
}


/**
 * \brief   The end of the system initialization is signalled only once after reset.
 *
 * \par Expected results
 * - CORESYNC_REQUEST_ERROR is returned for a semaphore which is already locked, its holder is not changed.
 */
void It_CoreSync_Set_SystemReady_SemaphoreLocked_ReturnsError( void )
{
#if defined(HSEM)
    hsem_Owner_t holder;
    hsem_Owner_t holderAfter;

    (void)CoreSync_Set_SystemReady();
    holder = itCoreSync_Get_Holder();

    TEST_ASSERT_EQUAL( HSEM_FLAG_ACTIVE, holder.Locked );

    TEST_ASSERT_EQUAL( CORESYNC_REQUEST_ERROR, CoreSync_Set_SystemReady() );

    holderAfter = itCoreSync_Get_Holder();

    TEST_ASSERT_EQUAL( HSEM_FLAG_ACTIVE, holderAfter.Locked );
    TEST_ASSERT_EQUAL( holder.Core,      holderAfter.Core );
    TEST_ASSERT_EQUAL( holder.Process,   holderAfter.Process );
#else
    TEST_IGNORE_MESSAGE( IT_CORESYNC_NO_HSEM );
#endif
}


/**
 * \brief   The wait ends when the end of the system initialization is signalled.
 *
 * \par Expected results
 * - CoreSync_Wait_SystemReady() returns, the semaphore stays locked.
 */
void It_CoreSync_Wait_SystemReady_ReturnsWhenReady( void )
{
#if defined(HSEM)
    hsem_Owner_t holder;

    (void)CoreSync_Set_SystemReady();

    CoreSync_Wait_SystemReady();

    holder = itCoreSync_Get_Holder();

    TEST_ASSERT_EQUAL( HSEM_FLAG_ACTIVE, holder.Locked );
#else
    TEST_IGNORE_MESSAGE( IT_CORESYNC_NO_HSEM );
#endif
}


/**
 * \brief   MCU without the HSEM can not signal the end of the system initialization.
 *
 * \par Expected results
 * - CORESYNC_REQUEST_ERROR is returned.
 */
void It_CoreSync_Set_SystemReady_WithoutHsem_ReturnsError( void )
{
#if !defined(HSEM)
    TEST_ASSERT_EQUAL( CORESYNC_REQUEST_ERROR, CoreSync_Set_SystemReady() );
#else
    TEST_IGNORE_MESSAGE( "MCU with HSEM" );
#endif
}
