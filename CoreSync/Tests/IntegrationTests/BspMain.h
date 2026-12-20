/**
 * \author Mr.Nobody
 * \file BspMain.h
 * \ingroup CoreSync
 * \brief Entry point of CoreSync integration test firmware (called by StartUp).
 *
 * StartUp calls BspMain() and gets this header through the interface library
 * BspMain_Lib (created by Tests/IntegrationTests/CMakeLists.txt). BspMain() is
 * implemented by ItTarget_CoreSync.c.
 */

#ifndef CORESYNC_ITTEST_BSPMAIN_H
#define CORESYNC_ITTEST_BSPMAIN_H

#ifdef __cplusplus
 extern "C" {
#endif /* __cplusplus */

/* ======================== EXPORTED FUNCTIONS ============================== */

void BspMain( void );

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CORESYNC_ITTEST_BSPMAIN_H */
