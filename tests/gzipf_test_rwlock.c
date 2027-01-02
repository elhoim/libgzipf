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

#include <common.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_memory.h"
#include "gzipf_test_rwlock.h"

#if defined( HAVE_GZIPF_TEST_RWLOCK )

#if !defined( __USE_GNU )
#define __USE_GNU
#define GZIPF_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( GZIPF_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef GZIPF_TEST_DEFINITION_GNU
#endif

static int (*gzipf_test_real_pthread_rwlock_init)( pthread_rwlock_t *, const pthread_rwlockattr_t * ) = NULL;
int gzipf_test_pthread_rwlock_init_attempts_before_fail = -1;

/* Custom pthread_rwlock_init for testing function error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_init(
      pthread_rwlock_t *rwlock,
      const pthread_rwlockattr_t *attributes )
{
	if( gzipf_test_real_pthread_rwlock_init == NULL )
	{
		gzipf_test_real_pthread_rwlock_init = dlsym(
		                                      RTLD_NEXT,
		                                      "pthread_rwlock_init" );

		if( gzipf_test_real_pthread_rwlock_init == NULL )
		{
			return( EINVAL );
		}
	}
	if( gzipf_test_pthread_rwlock_init_attempts_before_fail == 0 )
	{
		gzipf_test_pthread_rwlock_init_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( gzipf_test_pthread_rwlock_init_attempts_before_fail > 0 )
	{
		gzipf_test_pthread_rwlock_init_attempts_before_fail--;
	}
	return( gzipf_test_real_pthread_rwlock_init(
	         rwlock,
	         attributes ) );
}

static int (*gzipf_test_real_pthread_rwlock_destroy)( pthread_rwlock_t * ) = NULL;
int gzipf_test_pthread_rwlock_destroy_attempts_before_fail = -1;

/* Custom pthread_rwlock_destroy for testing function error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_destroy(
      pthread_rwlock_t *rwlock )
{
	if( gzipf_test_real_pthread_rwlock_destroy == NULL )
	{
		gzipf_test_real_pthread_rwlock_destroy = dlsym(
		                                         RTLD_NEXT,
		                                         "pthread_rwlock_destroy" );

		if( gzipf_test_real_pthread_rwlock_destroy == NULL )
		{
			return( EINVAL );
		}
	}
	if( gzipf_test_pthread_rwlock_destroy_attempts_before_fail == 0 )
	{
		gzipf_test_pthread_rwlock_destroy_attempts_before_fail = -1;

		/* Perform the destroy so that the lock is left in a usable state
		 */
		gzipf_test_real_pthread_rwlock_destroy(
		 rwlock );

		return( EBUSY );
	}
	else if( gzipf_test_pthread_rwlock_destroy_attempts_before_fail > 0 )
	{
		gzipf_test_pthread_rwlock_destroy_attempts_before_fail--;
	}
	return( gzipf_test_real_pthread_rwlock_destroy(
	         rwlock ) );
}

static int (*gzipf_test_real_pthread_rwlock_rdlock)( pthread_rwlock_t * ) = NULL;
int gzipf_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_rdlock for testing function error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_rdlock(
      pthread_rwlock_t *rwlock )
{
	if( gzipf_test_real_pthread_rwlock_rdlock == NULL )
	{
		gzipf_test_real_pthread_rwlock_rdlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_rdlock" );

		if( gzipf_test_real_pthread_rwlock_rdlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( gzipf_test_pthread_rwlock_rdlock_attempts_before_fail == 0 )
	{
		gzipf_test_pthread_rwlock_rdlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( gzipf_test_pthread_rwlock_rdlock_attempts_before_fail > 0 )
	{
		gzipf_test_pthread_rwlock_rdlock_attempts_before_fail--;
	}
	return( gzipf_test_real_pthread_rwlock_rdlock(
	         rwlock ) );
}

static int (*gzipf_test_real_pthread_rwlock_wrlock)( pthread_rwlock_t * ) = NULL;
int gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_wrlock for testing function error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_wrlock(
      pthread_rwlock_t *rwlock )
{
	if( gzipf_test_real_pthread_rwlock_wrlock == NULL )
	{
		gzipf_test_real_pthread_rwlock_wrlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_wrlock" );

		if( gzipf_test_real_pthread_rwlock_wrlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( gzipf_test_pthread_rwlock_wrlock_attempts_before_fail == 0 )
	{
		gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;

		return( EBUSY );
	}
	else if( gzipf_test_pthread_rwlock_wrlock_attempts_before_fail > 0 )
	{
		gzipf_test_pthread_rwlock_wrlock_attempts_before_fail--;
	}
	return( gzipf_test_real_pthread_rwlock_wrlock(
	         rwlock ) );
}

static int (*gzipf_test_real_pthread_rwlock_unlock)( pthread_rwlock_t * ) = NULL;
int gzipf_test_pthread_rwlock_unlock_attempts_before_fail = -1;

/* Custom pthread_rwlock_unlock for testing function error cases
 * Returns 0 if successful or an error value otherwise
 */
int pthread_rwlock_unlock(
      pthread_rwlock_t *rwlock )
{
	if( gzipf_test_real_pthread_rwlock_unlock == NULL )
	{
		gzipf_test_real_pthread_rwlock_unlock = dlsym(
		                                        RTLD_NEXT,
		                                        "pthread_rwlock_unlock" );

		if( gzipf_test_real_pthread_rwlock_unlock == NULL )
		{
			return( EINVAL );
		}
	}
	if( gzipf_test_pthread_rwlock_unlock_attempts_before_fail == 0 )
	{
		gzipf_test_pthread_rwlock_unlock_attempts_before_fail = -1;

		/* Perform the unlock so that the lock is left in a usable state
		 */
		gzipf_test_real_pthread_rwlock_unlock(
		 rwlock );

		return( EBUSY );
	}
	else if( gzipf_test_pthread_rwlock_unlock_attempts_before_fail > 0 )
	{
		gzipf_test_pthread_rwlock_unlock_attempts_before_fail--;
	}
	return( gzipf_test_real_pthread_rwlock_unlock(
	         rwlock ) );
}

#endif /* defined( HAVE_GZIPF_TEST_RWLOCK ) */

#if defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK )

/* Sets the number of attempts before a specific system function fails
 * Returns the previous value, which is -1 if the failure was triggered or not set,
 * or 0 if the failure type is not supported
 */
int gzipf_test_set_attempts_before_fail(
     int failure_type,
     int attempts )
{
	int *attempts_before_fail = NULL;
	int previous_value        = -1;

	switch( failure_type )
	{
#if defined( HAVE_GZIPF_TEST_MEMORY )
		case GZIPF_TEST_FAILURE_TYPE_MALLOC:
			attempts_before_fail = &gzipf_test_malloc_attempts_before_fail;
			break;

		case GZIPF_TEST_FAILURE_TYPE_MEMSET:
			attempts_before_fail = &gzipf_test_memset_attempts_before_fail;
			break;

		case GZIPF_TEST_FAILURE_TYPE_MEMCPY:
			attempts_before_fail = &gzipf_test_memcpy_attempts_before_fail;
			break;
#endif
#if defined( HAVE_GZIPF_TEST_RWLOCK )
		case GZIPF_TEST_FAILURE_TYPE_RWLOCK_INIT:
			attempts_before_fail = &gzipf_test_pthread_rwlock_init_attempts_before_fail;
			break;

		case GZIPF_TEST_FAILURE_TYPE_RWLOCK_RDLOCK:
			attempts_before_fail = &gzipf_test_pthread_rwlock_rdlock_attempts_before_fail;
			break;

		case GZIPF_TEST_FAILURE_TYPE_RWLOCK_WRLOCK:
			attempts_before_fail = &gzipf_test_pthread_rwlock_wrlock_attempts_before_fail;
			break;

		case GZIPF_TEST_FAILURE_TYPE_RWLOCK_UNLOCK:
			attempts_before_fail = &gzipf_test_pthread_rwlock_unlock_attempts_before_fail;
			break;

		case GZIPF_TEST_FAILURE_TYPE_RWLOCK_DESTROY:
			attempts_before_fail = &gzipf_test_pthread_rwlock_destroy_attempts_before_fail;
			break;
#endif
#if defined( HAVE_GZIPF_TEST_MEMORY )
		case GZIPF_TEST_FAILURE_TYPE_REALLOC:
			attempts_before_fail = &gzipf_test_realloc_attempts_before_fail;
			break;
#endif
		default:
			return( 0 );
	}
	previous_value        = *attempts_before_fail;
	*attempts_before_fail = attempts;

	return( previous_value );
}

/* Resets the number of attempts of all system functions, so that none fails
 */
void gzipf_test_reset_attempts_before_fail(
      void )
{
	int failure_type = 0;

	for( failure_type = 0;
	     failure_type < GZIPF_TEST_NUMBER_OF_FAILURE_TYPES;
	     failure_type++ )
	{
		gzipf_test_set_attempts_before_fail(
		 failure_type,
		 -1 );
	}
}

#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK ) */

