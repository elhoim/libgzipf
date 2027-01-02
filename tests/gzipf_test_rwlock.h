/*
 * Read/write lock functions for testing
 *
 * Copyright (C) 2019-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#if !defined( _GZIPF_TEST_RWLOCK_H )
#define _GZIPF_TEST_RWLOCK_H

#include <common.h>

#if defined( HAVE_PTHREAD_H ) && !defined( WINAPI )
#include <pthread.h>
#endif

#if defined( __cplusplus )
extern "C" {
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) && defined( HAVE_MULTI_THREAD_SUPPORT ) && defined( HAVE_PTHREAD_H ) && defined( HAVE_PTHREAD_RWLOCK_UNLOCK_HOOK ) && !defined( WINAPI ) && !defined( LIBGZIPF_DLL_IMPORT ) && !defined( __CYGWIN__ )

#define HAVE_GZIPF_TEST_RWLOCK	1

extern int gzipf_test_pthread_rwlock_init_attempts_before_fail;

extern int gzipf_test_pthread_rwlock_destroy_attempts_before_fail;

extern int gzipf_test_pthread_rwlock_rdlock_attempts_before_fail;

extern int gzipf_test_pthread_rwlock_wrlock_attempts_before_fail;

extern int gzipf_test_pthread_rwlock_unlock_attempts_before_fail;

#endif

#if defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK )

/* The system functions that can be made to fail
 */
enum GZIPF_TEST_FAILURE_TYPES
{
	GZIPF_TEST_FAILURE_TYPE_MALLOC		= 0,
	GZIPF_TEST_FAILURE_TYPE_REALLOC		= 1,
	GZIPF_TEST_FAILURE_TYPE_MEMSET		= 2,
	GZIPF_TEST_FAILURE_TYPE_MEMCPY		= 3,
	GZIPF_TEST_FAILURE_TYPE_RWLOCK_INIT	= 4,
	GZIPF_TEST_FAILURE_TYPE_RWLOCK_DESTROY	= 5,
	GZIPF_TEST_FAILURE_TYPE_RWLOCK_RDLOCK	= 6,
	GZIPF_TEST_FAILURE_TYPE_RWLOCK_WRLOCK	= 7,
	GZIPF_TEST_FAILURE_TYPE_RWLOCK_UNLOCK	= 8
};

#define GZIPF_TEST_NUMBER_OF_FAILURE_TYPES	9

int gzipf_test_set_attempts_before_fail(
     int failure_type,
     int attempts );

void gzipf_test_reset_attempts_before_fail(
      void );

#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK ) */

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _GZIPF_TEST_RWLOCK_H ) */

