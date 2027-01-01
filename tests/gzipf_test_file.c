/*
 * Library file type test program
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
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_SYS_TIME_H )
#include <sys/time.h>
#endif

#include <time.h>

#include "gzipf_test_functions.h"
#include "gzipf_test_getopt.h"
#include "gzipf_test_libbfio.h"
#include "gzipf_test_libcerror.h"
#include "gzipf_test_libgzipf.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_rwlock.h"

#include "../libgzipf/libgzipf_file.h"

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make gzipf_test_file generate verbose output
#define GZIPF_TEST_FILE_VERBOSE
 */

#define GZIPF_TEST_FILE_READ_BUFFER_SIZE	4096

uint8_t gzipf_test_file_data1[ 179 ] = {
	0x1f, 0x8b, 0x08, 0x08, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03, 0x74, 0x65, 0x73, 0x74, 0x2e, 0x74,
	0x78, 0x74, 0x00, 0x73, 0xcb, 0x2c, 0x2a, 0x2e, 0x51, 0x70, 0x8f, 0xf2, 0x0c, 0x50, 0xc8, 0x4d,
	0xcd, 0x4d, 0x4a, 0x2d, 0x52, 0x28, 0xcd, 0x4b, 0xce, 0xcf, 0x2d, 0x28, 0x4a, 0x2d, 0x2e, 0x4e,
	0x4d, 0x51, 0x28, 0x48, 0xac, 0xcc, 0xc9, 0x4f, 0x4c, 0x51, 0x48, 0xcb, 0x2f, 0x52, 0xc8, 0xc9,
	0x4c, 0x4a, 0xaf, 0xca, 0x2c, 0x48, 0x53, 0x28, 0x49, 0x2d, 0x2e, 0xc9, 0xcc, 0x4b, 0xd7, 0xe3,
	0x02, 0x00, 0x82, 0xdb, 0xa5, 0x73, 0x3d, 0x00, 0x00, 0x00, 0x1f, 0x8b, 0x08, 0x00, 0xd8, 0x16,
	0x14, 0x50, 0x00, 0x03, 0x0d, 0xcb, 0x31, 0x0a, 0x80, 0x30, 0x0c, 0x05, 0xd0, 0xdd, 0x53, 0xfc,
	0x13, 0x78, 0x0d, 0x71, 0x13, 0xdc, 0xdc, 0xa2, 0xf9, 0x62, 0xb0, 0x6d, 0xa4, 0x0d, 0x88, 0xb7,
	0xb7, 0xfb, 0x7b, 0x2b, 0x0f, 0x2f, 0x8a, 0x69, 0x9b, 0x17, 0x64, 0xe6, 0x9d, 0x15, 0x8f, 0x7c,
	0xc9, 0x45, 0xf1, 0x5a, 0x5c, 0x10, 0x55, 0x0b, 0xf3, 0x22, 0x09, 0x2a, 0x21, 0x38, 0xbd, 0xa2,
	0x91, 0x37, 0xa4, 0xaf, 0xca, 0xce, 0x82, 0x2d, 0xda, 0x38, 0xfc, 0x08, 0x21, 0xff, 0xbf, 0x49,
	0x00, 0x00, 0x00 };

#if !defined( LIBGZIPF_HAVE_BFIO )

LIBGZIPF_EXTERN \
int libgzipf_check_file_signature_file_io_handle(
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error );

LIBGZIPF_EXTERN \
int libgzipf_file_open_file_io_handle(
     libgzipf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libgzipf_error_t **error );

#endif /* !defined( LIBGZIPF_HAVE_BFIO ) */

/* Creates and opens a source file
 * Returns 1 if successful or -1 on error
 */
int gzipf_test_file_open_source(
     libgzipf_file_t **file,
     libbfio_handle_t *file_io_handle,
     libcerror_error_t **error )
{
	static char *function = "gzipf_test_file_open_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libgzipf_file_initialize(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize file.",
		 function );

		goto on_error;
	}
	result = libgzipf_file_open_file_io_handle(
	          *file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open file.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *file != NULL )
	{
		libgzipf_file_free(
		 file,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source file
 * Returns 1 if successful or -1 on error
 */
int gzipf_test_file_close_source(
     libgzipf_file_t **file,
     libcerror_error_t **error )
{
	static char *function = "gzipf_test_file_close_source";
	int result            = 0;

	if( file == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file.",
		 function );

		return( -1 );
	}
	if( libgzipf_file_close(
	     *file,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close file.",
		 function );

		result = -1;
	}
	if( libgzipf_file_free(
	     file,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free file.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libgzipf_file_initialize function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libgzipf_file_t *file           = NULL;
	int result                      = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 6;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_initialize(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	file = (libgzipf_file_t *) 0x12345678UL;

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	file = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libgzipf_file_initialize with malloc failing
		 */
		gzipf_test_malloc_attempts_before_fail = test_number;

		result = libgzipf_file_initialize(
		          &file,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( file != NULL )
			{
				libgzipf_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			GZIPF_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libgzipf_file_initialize with memset failing
		 */
		gzipf_test_memset_attempts_before_fail = test_number;

		result = libgzipf_file_initialize(
		          &file,
		          &error );

		if( gzipf_test_memset_attempts_before_fail != -1 )
		{
			gzipf_test_memset_attempts_before_fail = -1;

			if( file != NULL )
			{
				libgzipf_file_free(
				 &file,
				 NULL );
			}
		}
		else
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			GZIPF_TEST_ASSERT_IS_NULL(
			 "file",
			 file );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_file_free function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libgzipf_file_free(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_open function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_open(
     const system_character_t *source )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libgzipf_file_t *file    = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = gzipf_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libgzipf_file_open(
	          file,
	          narrow_source,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_open(
	          NULL,
	          narrow_source,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open(
	          file,
	          NULL,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open(
	          file,
	          narrow_source,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libgzipf_file_open(
	          file,
	          narrow_source,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libgzipf_file_open_wide function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_open_wide(
     const system_character_t *source )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libgzipf_file_t *file    = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = gzipf_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libgzipf_file_open_wide(
	          file,
	          wide_source,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_open_wide(
	          NULL,
	          wide_source,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_wide(
	          file,
	          NULL,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_wide(
	          file,
	          wide_source,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libgzipf_file_open_wide(
	          file,
	          wide_source,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libgzipf_file_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_open_file_io_handle(
     const system_character_t *source )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	size_t string_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	string_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          string_length,
	          &error );
#endif
	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_file_close function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libgzipf_file_close(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_open and libgzipf_file_close functions
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_open_close(
     const system_character_t *source )
{
	libcerror_error_t *error = NULL;
	libgzipf_file_t *file    = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libgzipf_file_open_wide(
	          file,
	          source,
	          LIBGZIPF_OPEN_READ,
	          &error );
#else
	result = libgzipf_file_open(
	          file,
	          source,
	          LIBGZIPF_OPEN_READ,
	          &error );
#endif

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libgzipf_file_open_wide(
	          file,
	          source,
	          LIBGZIPF_OPEN_READ,
	          &error );
#else
	result = libgzipf_file_open(
	          file,
	          source,
	          LIBGZIPF_OPEN_READ,
	          &error );
#endif

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "file",
	 file );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_file_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_signal_abort(
     libgzipf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libgzipf_file_signal_abort(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_signal_abort(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

/* Tests the libgzipf_internal_file_read_buffer_from_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_internal_file_read_buffer_from_file_io_handle(
     libgzipf_file_t *file )
{
	uint8_t buffer[ GZIPF_TEST_FILE_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = GZIPF_TEST_FILE_READ_BUFFER_SIZE;

	if( size < GZIPF_TEST_FILE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
	              (libgzipf_internal_file_t *) file,
	              ( (libgzipf_internal_file_t *) file )->file_io_handle,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libgzipf_file_seek_offset(
		          file,
		          -8,
		          SEEK_END,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
		              (libgzipf_internal_file_t *) file,
		              ( (libgzipf_internal_file_t *) file )->file_io_handle,
		              buffer,
		              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
		              &error );

		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
		              (libgzipf_internal_file_t *) file,
		              ( (libgzipf_internal_file_t *) file )->file_io_handle,
		              buffer,
		              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
		              &error );

		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		GZIPF_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % GZIPF_TEST_FILE_READ_BUFFER_SIZE;

#if defined( GZIPF_TEST_FILE_VERBOSE )
		fprintf(
		 stdout,
		 "libgzipf_file_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
		              (libgzipf_internal_file_t *) file,
		              ( (libgzipf_internal_file_t *) file )->file_io_handle,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libgzipf_file_get_offset(
		          file,
		          &offset,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libgzipf_file_seek_offset(
			          file,
			          0,
			          SEEK_SET,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			GZIPF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
	              NULL,
	              ( (libgzipf_internal_file_t *) file )->file_io_handle,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
	              (libgzipf_internal_file_t *) file,
	              ( (libgzipf_internal_file_t *) file )->file_io_handle,
	              NULL,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_internal_file_read_buffer_from_file_io_handle(
	              (libgzipf_internal_file_t *) file,
	              ( (libgzipf_internal_file_t *) file )->file_io_handle,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

/* Tests the libgzipf_file_read_buffer function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_read_buffer(
     libgzipf_file_t *file )
{
	uint8_t buffer[ GZIPF_TEST_FILE_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = GZIPF_TEST_FILE_READ_BUFFER_SIZE;

	if( size < GZIPF_TEST_FILE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Set offset to size - 8
		 */
		offset = libgzipf_file_seek_offset(
		          file,
		          -8,
		          SEEK_END,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) size - 8 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer on size boundary
		 */
		read_count = libgzipf_file_read_buffer(
		              file,
		              buffer,
		              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
		              &error );

		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libgzipf_file_read_buffer(
		              file,
		              buffer,
		              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
		              &error );

		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	remaining_size = size;

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		GZIPF_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		read_size = (size_t) random_number % GZIPF_TEST_FILE_READ_BUFFER_SIZE;

#if defined( GZIPF_TEST_FILE_VERBOSE )
		fprintf(
		 stdout,
		 "libgzipf_file_read_buffer: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libgzipf_file_read_buffer(
		              file,
		              buffer,
		              read_size,
		              &error );

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libgzipf_file_get_offset(
		          file,
		          &offset,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		remaining_size -= read_count;

		if( remaining_size == 0 )
		{
			offset = libgzipf_file_seek_offset(
			          file,
			          0,
			          SEEK_SET,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT64(
			 "offset",
			 offset,
			 (int64_t) 0 );

			GZIPF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );

			read_offset = 0;

			remaining_size = size;
		}
	}
	/* Reset offset to 0
	 */
	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	read_count = libgzipf_file_read_buffer(
	              NULL,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer(
	              file,
	              NULL,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_RWLOCK )

	/* Test libgzipf_file_read_buffer with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	if( gzipf_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libgzipf_file_read_buffer with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	gzipf_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              &error );

	if( gzipf_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		gzipf_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_GZIPF_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_read_buffer_at_offset function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_read_buffer_at_offset(
     libgzipf_file_t *file )
{
	uint8_t buffer[ GZIPF_TEST_FILE_READ_BUFFER_SIZE ];

	libcerror_error_t *error = NULL;
	time_t timestamp         = 0;
	size64_t remaining_size  = 0;
	size64_t size            = 0;
	size_t read_size         = 0;
	ssize_t read_count       = 0;
	off64_t offset           = 0;
	off64_t read_offset      = 0;
	int number_of_tests      = 1024;
	int random_number        = 0;
	int result               = 0;
	int test_number          = 0;

	/* Determine size
	 */
	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	read_size = GZIPF_TEST_FILE_READ_BUFFER_SIZE;

	if( size < GZIPF_TEST_FILE_READ_BUFFER_SIZE )
	{
		read_size = (size_t) size;
	}
	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) read_size );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( size > 8 )
	{
		/* Read buffer on size boundary
		 */
		read_count = libgzipf_file_read_buffer_at_offset(
		              file,
		              buffer,
		              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
		              size - 8,
		              &error );

		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Read buffer beyond size boundary
		 */
		read_count = libgzipf_file_read_buffer_at_offset(
		              file,
		              buffer,
		              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
		              size + 8,
		              &error );

		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 0 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Stress test read buffer
	 */
	timestamp = time(
	             NULL );

	srand(
	 (unsigned int) timestamp );

	for( test_number = 0;
	     test_number < number_of_tests;
	     test_number++ )
	{
		random_number = rand();

		GZIPF_TEST_ASSERT_GREATER_THAN_INT(
		 "random_number",
		 random_number,
		 -1 );

		if( size > 0 )
		{
			read_offset = (off64_t) random_number % size;
		}
		read_size = (size_t) random_number % GZIPF_TEST_FILE_READ_BUFFER_SIZE;

#if defined( GZIPF_TEST_FILE_VERBOSE )
		fprintf(
		 stdout,
		 "libgzipf_file_read_buffer_at_offset: at offset: %" PRIi64 " (0x%08" PRIx64 ") of size: %" PRIzd "\n",
		 read_offset,
		 read_offset,
		 read_size );
#endif
		read_count = libgzipf_file_read_buffer_at_offset(
		              file,
		              buffer,
		              read_size,
		              read_offset,
		              &error );

		remaining_size = size - read_offset;

		if( read_size > remaining_size )
		{
			read_size = (size_t) remaining_size;
		}
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) read_size );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		read_offset += read_count;

		result = libgzipf_file_get_offset(
		          file,
		          &offset,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 read_offset );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	read_count = libgzipf_file_read_buffer_at_offset(
	              NULL,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              NULL,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              (size_t) SSIZE_MAX + 1,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              -1,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_RWLOCK )

	/* Test libgzipf_file_read_buffer_at_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( gzipf_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libgzipf_file_read_buffer_at_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	gzipf_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              GZIPF_TEST_FILE_READ_BUFFER_SIZE,
	              0,
	              &error );

	if( gzipf_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		gzipf_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_GZIPF_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_seek_offset(
     libgzipf_file_t *file )
{
	libcerror_error_t *error = NULL;
	size64_t size            = 0;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_END,
	          &error );

	GZIPF_TEST_ASSERT_NOT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	size = (size64_t) offset;

	offset = libgzipf_file_seek_offset(
	          file,
	          1024,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 1024 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libgzipf_file_seek_offset(
	          file,
	          -512,
	          SEEK_CUR,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 512 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libgzipf_file_seek_offset(
	          file,
	          (off64_t) ( size + 512 ),
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) ( size + 512 ) );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Reset offset to 0
	 */
	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libgzipf_file_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libgzipf_file_seek_offset(
	          file,
	          -1,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libgzipf_file_seek_offset(
	          file,
	          -1,
	          SEEK_CUR,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	offset = libgzipf_file_seek_offset(
	          file,
	          (off64_t) ( -1 * ( size + 1 ) ),
	          SEEK_END,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_GZIPF_TEST_RWLOCK )

	/* Test libgzipf_file_seek_offset with pthread_rwlock_wrlock failing in libcthreads_read_write_lock_grab_for_write
	 */
	gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = 0;

	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	if( gzipf_test_pthread_rwlock_wrlock_attempts_before_fail != -1 )
	{
		gzipf_test_pthread_rwlock_wrlock_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libgzipf_file_seek_offset with pthread_rwlock_unlock failing in libcthreads_read_write_lock_release_for_write
	 */
	gzipf_test_pthread_rwlock_unlock_attempts_before_fail = 0;

	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	if( gzipf_test_pthread_rwlock_unlock_attempts_before_fail != -1 )
	{
		gzipf_test_pthread_rwlock_unlock_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 (int64_t) offset,
		 (int64_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_GZIPF_TEST_RWLOCK ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_get_offset function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_get_offset(
     libgzipf_file_t *file )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libgzipf_file_get_offset(
	          file,
	          &offset,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_get_offset(
	          NULL,
	          &offset,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_offset(
	          file,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_get_uncompressed_data_size function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_get_uncompressed_data_size(
     libgzipf_file_t *file )
{
	libcerror_error_t *error        = NULL;
	size64_t uncompressed_data_size = 0;
	int result                      = 0;

	/* Test regular cases
	 */
	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_get_uncompressed_data_size(
	          NULL,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_get_number_of_members function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_get_number_of_members(
     libgzipf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int number_of_members    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libgzipf_file_get_number_of_members(
	          file,
	          &number_of_members,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_get_number_of_members(
	          NULL,
	          &number_of_members,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_number_of_members(
	          file,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libgzipf_file_get_member_by_index function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_get_member_by_index(
     libgzipf_file_t *file )
{
	libcerror_error_t *error  = NULL;
	libgzipf_member_t *member = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libgzipf_file_get_member_by_index(
	          file,
	          0,
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "member",
	 member );

	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_get_member_by_index(
	          NULL,
	          0,
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "member",
	 member );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_member_by_index(
	          file,
	          -1,
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "member",
	 member );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_member_by_index(
	          file,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "member",
	 member );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_file_open, libgzipf_file_open_wide and libgzipf_file_open_file_io_handle
 * error and in-memory cases
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_open_memory(
     void )
{
	uint8_t corrupted_data[ 179 ];
	uint8_t read_buffer[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	void *memcpy_result              = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Test libgzipf_file_open error cases
	 */
	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open(
	          NULL,
	          "nonexistent.gz",
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open(
	          file,
	          NULL,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open(
	          file,
	          "nonexistent.gz",
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open(
	          file,
	          "nonexistent_libgzipf_test_file.gz",
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libgzipf_file_open_wide(
	          NULL,
	          L"nonexistent.gz",
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_wide(
	          file,
	          NULL,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_wide(
	          file,
	          L"nonexistent.gz",
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_wide(
	          file,
	          L"nonexistent_libgzipf_test_file.gz",
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Test libgzipf_file_open_file_io_handle error cases and double open
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_file_data1,
	          179,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          NULL,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test corrupted CRC footer detection
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 gzipf_test_file_data1,
	                 179 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	/* Flip a bit in the first member CRC-32 footer
	 */
	corrupted_data[ 82 ] ^= 0xff;

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          corrupted_data,
	          179,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libgzipf_file_read_buffer(
	              file,
	              read_buffer,
	              64,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test corrupted uncompressed stream size in footer
	 */
	corrupted_data[ 82 ] ^= 0xff;
	corrupted_data[ 86 ] ^= 0xff;

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          corrupted_data,
	          179,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libgzipf_file_read_buffer(
	              file,
	              read_buffer,
	              64,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_file_is_corrupted function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_is_corrupted(
     libgzipf_file_t *file )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libgzipf_file_is_corrupted(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libgzipf_file_is_corrupted(
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

/* Tests the libgzipf_internal_file_open_read function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_internal_file_open_read(
     libgzipf_file_t *file )
{
	uint8_t small_data[ 4 ] = { 0x1f, 0x8b, 0x08, 0x00 };

	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libgzipf_file_t *test_file               = NULL;
	libgzipf_internal_file_t *internal_file  = NULL;
	libgzipf_io_handle_t *saved_io_handle    = NULL;
	int result                               = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 10;
	int test_number                          = 0;
#endif

	/* Test error cases
	 */
	result = libgzipf_internal_file_open_read(
	          NULL,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_open_read(
	          (libgzipf_internal_file_t *) file,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test missing io_handle, cache already set, get_size failure, and file_size < 10
	 */
	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libgzipf_internal_file_t *) test_file;

	saved_io_handle          = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = libgzipf_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->io_handle = saved_io_handle;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_file->compressed_segments_cache = (libfcache_cache_t *) 0x12345678UL;

	result = libgzipf_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	internal_file->compressed_segments_cache = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test with NULL file_io_handle (libbfio_handle_get_size fails)
	 */
	result = libgzipf_internal_file_open_read(
	          internal_file,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with file size < 10 bytes
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          small_data,
	          4,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_internal_file_open_read(
	          (libgzipf_internal_file_t *) test_file,
	          file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	/* Test libgzipf_internal_file_open_read with malloc failing
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_file_data1,
	          179,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libgzipf_file_initialize(
		          &test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		gzipf_test_malloc_attempts_before_fail = test_number;

		result = libgzipf_internal_file_open_read(
		          (libgzipf_internal_file_t *) test_file,
		          file_io_handle,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( test_file != NULL )
			{
				libgzipf_file_close(
				 test_file,
				 NULL );
				libgzipf_file_free(
				 &test_file,
				 NULL );
			}
		}
		else
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );

			result = libgzipf_file_free(
			          &test_file,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( test_file != NULL )
	{
		libgzipf_file_free(
		 &test_file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_internal_file_read_deflate_block, stream, header, footer, members,
 * and get_compressed_segment_at_offset functions
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_internal_file_read_functions(
     libgzipf_file_t *file )
{
	uint8_t bad_deflate_data[ 24 ] = {
		0x1f, 0x8b, 0x08, 0x00, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03,
		0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00 };
	uint8_t truncated_deflate_data[ 12 ] = {
		0x1f, 0x8b, 0x08, 0x00, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03,
		0x01, 0x07 };
	uint8_t truncated_footer_data[ 25 ] = {
		0x1f, 0x8b, 0x08, 0x00, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03,
		0x01, 0x05, 0x00, 0xfa, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f,
		0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t two_block_data[ 43 ] = {
		0x1f, 0x8b, 0x08, 0x09, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03,
		0x6f, 0x6e, 0x65, 0x2e, 0x74, 0x78, 0x74, 0x00,
		0x00, 0x07, 0x00, 0xf8, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20,
		0x01, 0x00, 0x00, 0xff, 0xff,
		0x05, 0x6f, 0x57, 0xde, 0x07, 0x00, 0x00, 0x00 };
	uint8_t small_data[ 4 ] = { 0x1f, 0x8b, 0x08, 0x00 };

	libbfio_handle_t *file_io_handle                = NULL;
	libcerror_error_t *error                        = NULL;
	libgzipf_compressed_segment_t *compressed_seg   = NULL;
	libgzipf_file_t *test_file                      = NULL;
	libgzipf_internal_file_t *internal_file         = NULL;
	libgzipf_member_descriptor_t *member_descriptor = NULL;
	size64_t uncompressed_data_size                 = 0;
	off64_t element_data_offset                     = 0;
	size_t compressed_block_size                    = 0;
	size_t uncompressed_block_size                  = 0;
	uint8_t decompression_error                     = 0;
	uint8_t is_last_block                           = 0;
	int is_corrupted                                = 0;
	int result                                      = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int number_of_malloc_fail_tests                 = 5;
	int test_number                                 = 0;
#endif

	internal_file = (libgzipf_internal_file_t *) file;

	result = libgzipf_member_descriptor_initialize(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test libgzipf_internal_file_read_deflate_block argument errors
	 */
	result = libgzipf_internal_file_read_deflate_block(
	          NULL,
	          internal_file->file_io_handle,
	          0,
	          member_descriptor,
	          &compressed_block_size,
	          &uncompressed_block_size,
	          &is_last_block,
	          &decompression_error,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_block(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          NULL,
	          &compressed_block_size,
	          &uncompressed_block_size,
	          &is_last_block,
	          &decompression_error,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_block(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          member_descriptor,
	          NULL,
	          &uncompressed_block_size,
	          &is_last_block,
	          &decompression_error,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_block(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          member_descriptor,
	          &compressed_block_size,
	          NULL,
	          &is_last_block,
	          &decompression_error,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_block(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          member_descriptor,
	          &compressed_block_size,
	          &uncompressed_block_size,
	          NULL,
	          &decompression_error,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_block(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          member_descriptor,
	          &compressed_block_size,
	          &uncompressed_block_size,
	          &is_last_block,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_block(
	          internal_file,
	          NULL,
	          0,
	          member_descriptor,
	          &compressed_block_size,
	          &uncompressed_block_size,
	          &is_last_block,
	          &decompression_error,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libgzipf_internal_file_read_deflate_stream argument errors
	 */
	result = libgzipf_internal_file_read_deflate_stream(
	          NULL,
	          internal_file->file_io_handle,
	          member_descriptor,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_deflate_stream(
	          internal_file,
	          internal_file->file_io_handle,
	          NULL,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libgzipf_internal_file_read_member_header argument errors
	 */
	result = libgzipf_internal_file_read_member_header(
	          NULL,
	          internal_file->file_io_handle,
	          0,
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_member_header(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_member_header(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libgzipf_internal_file_read_member_footer argument errors
	 */
	result = libgzipf_internal_file_read_member_footer(
	          NULL,
	          internal_file->file_io_handle,
	          0,
	          member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_read_member_footer(
	          internal_file,
	          internal_file->file_io_handle,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libgzipf_internal_file_read_members argument errors
	 */
	result = libgzipf_internal_file_read_members(
	          NULL,
	          internal_file->file_io_handle,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test libgzipf_internal_file_get_compressed_segment_at_offset argument errors
	 */
	result = libgzipf_internal_file_get_compressed_segment_at_offset(
	          NULL,
	          internal_file->file_io_handle,
	          0,
	          &element_data_offset,
	          &compressed_seg,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_internal_file_get_compressed_segment_at_offset(
	          internal_file,
	          internal_file->file_io_handle,
	          -1,
	          &element_data_offset,
	          &compressed_seg,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test invalid DEFLATE data (Z_DATA_ERROR path)
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          bad_deflate_data,
	          24,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          test_file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          test_file,
	          &uncompressed_data_size,
	          &error );

#if ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_INFLATE ) ) || defined( ZLIB_DLL )
	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#else
	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	is_corrupted = libgzipf_file_is_corrupted(
	                test_file,
	                &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "is_corrupted",
	 is_corrupted,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* ( defined( HAVE_ZLIB ) && defined( HAVE_ZLIB_INFLATE ) ) || defined( ZLIB_DLL ) */

	result = libgzipf_file_close(
	          test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test truncated DEFLATE data (Z_BUF_ERROR path)
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          truncated_deflate_data,
	          12,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          test_file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          test_file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	is_corrupted = libgzipf_file_is_corrupted(
	                test_file,
	                &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "is_corrupted",
	 is_corrupted,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libgzipf_file_close(
	          test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test truncated member footer
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          truncated_footer_data,
	          25,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          test_file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          test_file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_close(
	          test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test two-block GZIP member and early offset break
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          two_block_data,
	          43,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          test_file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_internal_file_read_member_header(
	          (libgzipf_internal_file_t *) test_file,
	          file_io_handle,
	          0,
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_internal_file_read_deflate_stream(
	          (libgzipf_internal_file_t *) test_file,
	          file_io_handle,
	          member_descriptor,
	          100,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_internal_file_read_deflate_stream(
	          (libgzipf_internal_file_t *) test_file,
	          file_io_handle,
	          member_descriptor,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_descriptor_free(
	          &member_descriptor,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_close(
	          test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test libgzipf_file_open_file_io_handle with file_size < 10 (open_read failure)
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          small_data,
	          4,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          test_file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test libgzipf_file_open and libgzipf_file_open_wide with nonexistent file
	 */
	result = libgzipf_file_initialize(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open(
	          test_file,
	          "nonexistent_gzipf_test.gz",
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	result = libgzipf_file_open_wide(
	          test_file,
	          L"nonexistent_gzipf_test.gz",
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	result = libgzipf_file_free(
	          &test_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	/* Test libgzipf_internal_file_read_member_header and read_member_footer with malloc failing
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_file_data1,
	          179,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		result = libgzipf_file_initialize(
		          &test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libgzipf_file_open_file_io_handle(
		          test_file,
		          file_io_handle,
		          LIBGZIPF_OPEN_READ,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		gzipf_test_malloc_attempts_before_fail = test_number;

		result = libgzipf_internal_file_read_member_header(
		          (libgzipf_internal_file_t *) test_file,
		          file_io_handle,
		          0,
		          &member_descriptor,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			if( member_descriptor != NULL )
			{
				libgzipf_member_descriptor_free(
				 &member_descriptor,
				 NULL );
			}
		}
		else
		{
			if( result == -1 )
			{
				GZIPF_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			else
			{
				GZIPF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
		result = libgzipf_file_close(
		          test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libgzipf_file_free(
		          &test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test libgzipf_internal_file_read_members with malloc failing
	 */
	for( test_number = 0;
	     test_number < 12;
	     test_number++ )
	{
		result = libgzipf_file_initialize(
		          &test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libgzipf_file_open_file_io_handle(
		          test_file,
		          file_io_handle,
		          LIBGZIPF_OPEN_READ,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		gzipf_test_malloc_attempts_before_fail = test_number;

		result = libgzipf_internal_file_read_members(
		          (libgzipf_internal_file_t *) test_file,
		          file_io_handle,
		          -1,
		          &error );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;
		}
		else
		{
			if( result == -1 )
			{
				GZIPF_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			else
			{
				GZIPF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
			}
		}
		result = libgzipf_file_close(
		          test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libgzipf_file_free(
		          &test_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( member_descriptor != NULL )
	{
		libgzipf_member_descriptor_free(
		 &member_descriptor,
		 NULL );
	}
	if( test_file != NULL )
	{
		libgzipf_file_free(
		 &test_file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_internal_file_seek_offset function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_internal_file_seek_offset(
     libgzipf_file_t *file )
{
	libcerror_error_t *error = NULL;
	off64_t offset           = 0;

	/* Test regular cases
	 */
	offset = libgzipf_internal_file_seek_offset(
	          (libgzipf_internal_file_t *) file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	offset = libgzipf_internal_file_seek_offset(
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libgzipf_internal_file_seek_offset(
	          (libgzipf_internal_file_t *) file,
	          -1,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libgzipf_internal_file_seek_offset(
	          (libgzipf_internal_file_t *) file,
	          0,
	          -1,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

/* Tests opening and reading multi-member and corrupted GZIP streams in memory
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_open_read_in_memory(
     void )
{
	uint8_t multi_member_data[ 72 ] = {
		0x1f, 0x8b, 0x08, 0x09, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03, 0x6f, 0x6e, 0x65, 0x2e, 0x74, 0x78,
		0x74, 0x00, 0x01, 0x07, 0x00, 0xf8, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x05, 0x6f,
		0x57, 0xde, 0x07, 0x00, 0x00, 0x00, 0x1f, 0x8b, 0x08, 0x08, 0xd8, 0x16, 0x14, 0x50, 0x00, 0x03,
		0x74, 0x77, 0x6f, 0x2e, 0x74, 0x78, 0x74, 0x00, 0x2b, 0xcf, 0x2f, 0xca, 0x49, 0x51, 0x04, 0x00,
		0xe8, 0x98, 0x84, 0x71, 0x06, 0x00, 0x00, 0x00 };
	uint8_t buffer[ 32 ];
	uint8_t corrupted_data[ 72 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	libgzipf_member_t *member        = NULL;
	void *memcpy_result              = NULL;
	size64_t uncompressed_data_size  = 0;
	ssize_t read_count               = 0;
	uint8_t operating_system         = 0;
	int is_corrupted                 = 0;
	int number_of_members            = 0;
	int result                       = 0;

	/* Test multi-member GZIP stream with verbose debug output
	 */
	libgzipf_notify_set_stream(
	 NULL,
	 NULL );
	libgzipf_notify_set_verbose(
	 1 );

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          multi_member_data,
	          72,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_is_corrupted(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (uint64_t) 13 );

	result = libgzipf_file_get_number_of_members(
	          file,
	          &number_of_members,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "number_of_members",
	 number_of_members,
	 2 );

	result = libgzipf_file_get_member_by_index(
	          file,
	          0,
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_member_get_operating_system(
	          member,
	          &operating_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT8(
	 "operating_system",
	 operating_system,
	 3 );

	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              32,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 13 );

	result = memory_compare(
	          buffer,
	          "Hello, world!",
	          13 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	libgzipf_notify_set_verbose(
	 0 );

	/* Test corrupted GZIP stream (CRC mismatch in member footer)
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 multi_member_data,
	                 38 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	corrupted_data[ 30 ] ^= 0xff;

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          corrupted_data,
	          38,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test corrupted GZIP stream (uncompressed size mismatch in member footer)
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 multi_member_data,
	                 38 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	corrupted_data[ 34 ] = 0x99;

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          corrupted_data,
	          38,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test corrupted GZIP stream (valid member 1 + corrupted 2nd member header)
	 */
	memcpy_result = memory_copy(
	                 corrupted_data,
	                 multi_member_data,
	                 48 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "memcpy_result",
	 memcpy_result );
	corrupted_data[ 38 ] = 0x00;
	corrupted_data[ 39 ] = 0x00;

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          corrupted_data,
	          48,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	is_corrupted = libgzipf_file_is_corrupted(
	                file,
	                &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "is_corrupted",
	 is_corrupted,
	 1 );

	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	libgzipf_notify_set_verbose(
	 0 );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Two members, the first consists of multiple DEFLATE blocks that do not end on a byte boundary
 * The uncompressed data is: "Hello, world! Goodbye." and "Second member."
 */
uint8_t gzipf_test_file_data2[ 81 ] = {
	0x1f, 0x8b, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xf2, 0x48, 0xcd, 0xc9, 0xc9, 0xd7,
	0x51, 0x00, 0x08, 0xa0, 0xf2, 0xfc, 0xa2, 0x9c, 0x14, 0x45, 0x05, 0x80, 0x00, 0x73, 0xcf, 0xcf,
	0x4f, 0x49, 0xaa, 0x4c, 0xd5, 0x03, 0x00, 0x30, 0x3d, 0x0b, 0x48, 0x16, 0x00, 0x00, 0x00,
	0x1f, 0x8b, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x0b, 0x4e, 0x4d, 0xce, 0xcf, 0x4b,
	0x51, 0xc8, 0x4d, 0xcd, 0x4d, 0x4a, 0x2d, 0xd2, 0x03, 0x00, 0x3f, 0x84, 0x2c, 0xff, 0x0e, 0x00,
	0x00, 0x00 };

/* Reads the data at a specific offset and compares it with the expected data
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_compare_data_at_offset(
     libgzipf_file_t *file,
     off64_t offset,
     size_t size,
     const char *expected_data )
{
	uint8_t buffer[ 64 ];

	libcerror_error_t *error = NULL;
	ssize_t read_count       = 0;
	int result               = 0;

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              size,
	              offset,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) size );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          buffer,
	          &( expected_data[ offset ] ),
	          size );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests reading from a file with multiple DEFLATE blocks and members
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_read_multiple_blocks(
     void )
{
	const char *expected_data        = "Hello, world! Goodbye.Second member.";

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	size64_t uncompressed_data_size  = 0;
	int number_of_members            = 0;
	int result                       = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	uint8_t buffer[ 4 ];

	ssize_t read_count               = 0;
#endif

	/* Initialize test
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_file_data2,
	          81,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_file_open_source(
	          &file,
	          file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reads that end within the first DEFLATE block and continue in later blocks
	 */
	result = gzipf_test_file_compare_data_at_offset(
	          file,
	          0,
	          3,
	          expected_data );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_file_compare_data_at_offset(
	          file,
	          9,
	          3,
	          expected_data );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_file_compare_data_at_offset(
	          file,
	          15,
	          7,
	          expected_data );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_file_compare_data_at_offset(
	          file,
	          22,
	          14,
	          expected_data );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_file_compare_data_at_offset(
	          file,
	          0,
	          36,
	          expected_data );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (uint64_t) 36 );

	result = libgzipf_file_get_number_of_members(
	          file,
	          &number_of_members,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "number_of_members",
	 number_of_members,
	 2 );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	/* Test error case where copying the cached data into the buffer fails
	 */
	gzipf_test_memcpy_attempts_before_fail = 0;

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              3,
	              0,
	              &error );

	if( gzipf_test_memcpy_attempts_before_fail != -1 )
	{
		gzipf_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		GZIPF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = gzipf_test_file_close_source(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libgzipf_file functions on a file that was not opened and on a member without data
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_not_opened_and_empty_member(
     void )
{
	uint8_t empty_member_data[ 20 ] = {
		0x1f, 0x8b, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00 };
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	libgzipf_member_t *member        = NULL;
	size64_t uncompressed_data_size  = 1;
	off64_t offset                   = 0;
	ssize_t read_count               = 0;
	int result                       = 0;

	result = libgzipf_file_initialize(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on a file that was not opened
	 */
	result = libgzipf_file_close(
	          file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              16,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	read_count = libgzipf_file_read_buffer_at_offset(
	              file,
	              buffer,
	              16,
	              0,
	              &error );

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libgzipf_file_seek_offset(
	          file,
	          0,
	          SEEK_SET,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_offset(
	          file,
	          &offset,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (uint64_t) 1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test opening a member without data
	 */
	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          empty_member_data,
	          20,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ_WRITE,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBGZIPF_OPEN_READ,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_get_uncompressed_data_size(
	          file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "uncompressed_data_size",
	 uncompressed_data_size,
	 (uint64_t) 0 );

	result = libgzipf_file_get_member_by_index(
	          file,
	          0,
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error case where the member value is already set
	 */
	result = libgzipf_file_get_member_by_index(
	          file,
	          0,
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libgzipf_member_free(
	          &member,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_free(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests reading a file with IO operations failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_io_failures(
     void )
{
	uint8_t buffer[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	ssize_t read_count               = 0;
	int attempts                     = 0;
	int operation                    = 0;
	int result                       = 0;
	int triggered                    = 0;

	for( operation = GZIPF_TEST_IO_OPERATION_IS_OPEN;
	     operation <= GZIPF_TEST_IO_OPERATION_GET_SIZE;
	     operation++ )
	{
		for( attempts = 0;
		     attempts < 32;
		     attempts++ )
		{
			result = gzipf_test_initialize_failing_file_io_handle(
			          &file_io_handle,
			          gzipf_test_file_data2,
			          81,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libgzipf_file_initialize(
			          &file,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			read_count = -1;

			gzipf_test_failing_io_operation            = operation;
			gzipf_test_failing_io_attempts_before_fail = attempts;

			result = libgzipf_file_open_file_io_handle(
			          file,
			          file_io_handle,
			          LIBGZIPF_OPEN_READ,
			          &error );

			if( result == 1 )
			{
				read_count = libgzipf_file_read_buffer(
				              file,
				              buffer,
				              64,
				              &error );

				if( read_count != -1 )
				{
					result = libgzipf_file_close(
					          file,
					          &error );
				}
				else
				{
					result = -1;
				}
			}
			triggered = ( gzipf_test_failing_io_attempts_before_fail == -1 );

			gzipf_test_failing_io_attempts_before_fail = -1;

			if( triggered == 0 )
			{
				GZIPF_TEST_ASSERT_EQUAL_SSIZE(
				 "read_count",
				 read_count,
				 (ssize_t) 36 );

				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );
			}
			if( result == -1 )
			{
				GZIPF_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );
			}
			result = libgzipf_file_free(
			          &file,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( triggered == 0 )
			{
				break;
			}
		}
		GZIPF_TEST_ASSERT_LESS_THAN_INT(
		 "attempts",
		 attempts,
		 32 );
	}
	return( 1 );

on_error:
	gzipf_test_failing_io_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK )

/* The functions that are tested with system functions failing
 */
enum GZIPF_TEST_FILE_FUNCTIONS
{
	GZIPF_TEST_FILE_FUNCTION_INITIALIZE,
	GZIPF_TEST_FILE_FUNCTION_CHECK_SIGNATURE,
	GZIPF_TEST_FILE_FUNCTION_CHECK_SIGNATURE_WIDE,
	GZIPF_TEST_FILE_FUNCTION_OPEN,
	GZIPF_TEST_FILE_FUNCTION_OPEN_WIDE,
	GZIPF_TEST_FILE_FUNCTION_OPEN_FILE_IO_HANDLE,
	GZIPF_TEST_FILE_FUNCTION_FREE,
	GZIPF_TEST_FILE_FUNCTION_READ_BUFFER,
	GZIPF_TEST_FILE_FUNCTION_READ_BUFFER_AT_OFFSET,
	GZIPF_TEST_FILE_FUNCTION_SEEK_OFFSET,
	GZIPF_TEST_FILE_FUNCTION_GET_OFFSET,
	GZIPF_TEST_FILE_FUNCTION_GET_UNCOMPRESSED_DATA_SIZE,
	GZIPF_TEST_FILE_FUNCTION_GET_NUMBER_OF_MEMBERS,
	GZIPF_TEST_FILE_FUNCTION_GET_MEMBER_BY_INDEX,
	GZIPF_TEST_FILE_FUNCTION_IS_CORRUPTED,
	GZIPF_TEST_FILE_FUNCTION_CLOSE,
	GZIPF_TEST_FILE_FUNCTION_CLOSE_OPENED_BY_NAME
};

/* Tests the public libgzipf_file functions with memory and read/write lock functions failing
 * Every function must either fail and set an error or succeed with the correct result
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_system_function_failures(
     void )
{
	char narrow_name[ 20 ]           = "gzipf_test_file.gz";
	uint8_t buffer[ 64 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	libgzipf_member_t *member        = NULL;
	FILE *file_stream                = NULL;
	size64_t value_size64            = 0;
	off64_t value_offset             = 0;
	ssize_t read_count               = 0;
	size_t write_count               = 0;
	int attempts                     = 0;
	int expected_result              = 0;
	int failure_type                 = 0;
	int function_index               = 0;
	int number_of_members            = 0;
	int result                       = 0;
	int triggered                    = 0;

#if defined( HAVE_WIDE_CHARACTER_TYPE )
	wchar_t wide_name[ 20 ]          = L"gzipf_test_file.gz";
#endif

	/* Initialize test
	 */
	file_stream = file_stream_open(
	               narrow_name,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               gzipf_test_file_data2,
	               81 );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 81 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( function_index = GZIPF_TEST_FILE_FUNCTION_INITIALIZE;
	     function_index <= GZIPF_TEST_FILE_FUNCTION_CLOSE_OPENED_BY_NAME;
	     function_index++ )
	{
		for( failure_type = 0;
		     failure_type < GZIPF_TEST_NUMBER_OF_FAILURE_TYPES;
		     failure_type++ )
		{
			/* zlib does not check the result of memcpy
			 */
			if( failure_type == GZIPF_TEST_FAILURE_TYPE_MEMCPY )
			{
				continue;
			}
			/* The functions that use an open file are tested with grabbing and releasing its lock failing
			 */
			if( ( function_index < GZIPF_TEST_FILE_FUNCTION_READ_BUFFER )
			 && ( failure_type >= GZIPF_TEST_FAILURE_TYPE_RWLOCK_RDLOCK ) )
			{
				continue;
			}
			for( attempts = 0;
			     attempts < 128;
			     attempts++ )
			{
				result = gzipf_test_open_file_io_handle(
				          &file_io_handle,
				          gzipf_test_file_data2,
				          81,
				          &error );

				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				/* Let the library open and close the file IO handle
				 */
				result = libbfio_handle_close(
				          file_io_handle,
				          &error );

				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				if( function_index >= GZIPF_TEST_FILE_FUNCTION_OPEN )
				{
					result = libgzipf_file_initialize(
					          &file,
					          &error );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( function_index == GZIPF_TEST_FILE_FUNCTION_CLOSE_OPENED_BY_NAME )
				{
					result = libgzipf_file_open(
					          file,
					          narrow_name,
					          LIBGZIPF_OPEN_READ,
					          &error );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				else if( function_index >= GZIPF_TEST_FILE_FUNCTION_FREE )
				{
					result = libgzipf_file_open_file_io_handle(
					          file,
					          file_io_handle,
					          LIBGZIPF_OPEN_READ,
					          &error );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				/* Read all data, which determines the members and the data to free
				 */
				if( ( function_index == GZIPF_TEST_FILE_FUNCTION_FREE )
				 || ( function_index == GZIPF_TEST_FILE_FUNCTION_GET_NUMBER_OF_MEMBERS )
				 || ( function_index == GZIPF_TEST_FILE_FUNCTION_GET_MEMBER_BY_INDEX )
				 || ( function_index == GZIPF_TEST_FILE_FUNCTION_CLOSE ) )
				{
					read_count = libgzipf_file_read_buffer(
					              file,
					              buffer,
					              64,
					              &error );

					GZIPF_TEST_ASSERT_EQUAL_SSIZE(
					 "read_count",
					 read_count,
					 (ssize_t) 36 );
				}
				value_offset      = -1;
				value_size64      = 0;
				number_of_members = 0;

				gzipf_test_set_attempts_before_fail(
				 failure_type,
				 attempts );

				switch( function_index )
				{
					case GZIPF_TEST_FILE_FUNCTION_INITIALIZE:
						result = libgzipf_file_initialize(
						          &file,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_CHECK_SIGNATURE:
						result = libgzipf_check_file_signature(
						          narrow_name,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_CHECK_SIGNATURE_WIDE:
#if defined( HAVE_WIDE_CHARACTER_TYPE )
						result = libgzipf_check_file_signature_wide(
						          wide_name,
						          &error );
#else
						result = 1;
#endif
						break;

					case GZIPF_TEST_FILE_FUNCTION_OPEN:
						result = libgzipf_file_open(
						          file,
						          narrow_name,
						          LIBGZIPF_OPEN_READ,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_OPEN_WIDE:
#if defined( HAVE_WIDE_CHARACTER_TYPE )
						result = libgzipf_file_open_wide(
						          file,
						          wide_name,
						          LIBGZIPF_OPEN_READ,
						          &error );
#else
						result = 1;
#endif
						break;

					case GZIPF_TEST_FILE_FUNCTION_OPEN_FILE_IO_HANDLE:
						result = libgzipf_file_open_file_io_handle(
						          file,
						          file_io_handle,
						          LIBGZIPF_OPEN_READ,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_READ_BUFFER:
						result     = 1;
						read_count = libgzipf_file_read_buffer(
						              file,
						              buffer,
						              64,
						              &error );

						if( read_count == -1 )
						{
							result = -1;
						}
						break;

					case GZIPF_TEST_FILE_FUNCTION_READ_BUFFER_AT_OFFSET:
						result     = 1;
						read_count = libgzipf_file_read_buffer_at_offset(
						              file,
						              buffer,
						              36,
						              0,
						              &error );

						if( read_count == -1 )
						{
							result = -1;
						}
						break;

					case GZIPF_TEST_FILE_FUNCTION_SEEK_OFFSET:
						result       = 1;
						value_offset = libgzipf_file_seek_offset(
						                file,
						                -4,
						                SEEK_END,
						                &error );

						if( value_offset == -1 )
						{
							result = -1;
						}
						break;

					case GZIPF_TEST_FILE_FUNCTION_GET_OFFSET:
						result = libgzipf_file_get_offset(
						          file,
						          &value_offset,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_GET_UNCOMPRESSED_DATA_SIZE:
						result = libgzipf_file_get_uncompressed_data_size(
						          file,
						          &value_size64,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_GET_NUMBER_OF_MEMBERS:
						result = libgzipf_file_get_number_of_members(
						          file,
						          &number_of_members,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_GET_MEMBER_BY_INDEX:
						result = libgzipf_file_get_member_by_index(
						          file,
						          1,
						          &member,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_FREE:
						result = libgzipf_file_free(
						          &file,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_IS_CORRUPTED:
						result = libgzipf_file_is_corrupted(
						          file,
						          &error );
						break;

					case GZIPF_TEST_FILE_FUNCTION_CLOSE:
					case GZIPF_TEST_FILE_FUNCTION_CLOSE_OPENED_BY_NAME:
						result = libgzipf_file_close(
						          file,
						          &error );

						if( result == 0 )
						{
							result = 1;
						}
						break;

					default:
						result = 0;
						break;
				}
				triggered = ( gzipf_test_set_attempts_before_fail(
				               failure_type,
				               -1 ) == -1 );

				if( result == -1 )
				{
					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "triggered",
					 triggered,
					 1 );

					GZIPF_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				else
				{
					expected_result = 1;

					if( function_index == GZIPF_TEST_FILE_FUNCTION_IS_CORRUPTED )
					{
						expected_result = 0;
					}
					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 expected_result );

					GZIPF_TEST_ASSERT_IS_NULL(
					 "error",
					 error );
				}
				/* Without an injected failure the values must be correct
				 */
				if( triggered == 0 )
				{
					switch( function_index )
					{
						case GZIPF_TEST_FILE_FUNCTION_READ_BUFFER:
						case GZIPF_TEST_FILE_FUNCTION_READ_BUFFER_AT_OFFSET:
							GZIPF_TEST_ASSERT_EQUAL_SSIZE(
							 "read_count",
							 read_count,
							 (ssize_t) 36 );

							result = memory_compare(
							          buffer,
							          "Hello, world! Goodbye.Second member.",
							          36 );

							GZIPF_TEST_ASSERT_EQUAL_INT(
							 "result",
							 result,
							 0 );
							break;

						case GZIPF_TEST_FILE_FUNCTION_SEEK_OFFSET:
							GZIPF_TEST_ASSERT_EQUAL_INT64(
							 "value_offset",
							 (int64_t) value_offset,
							 (int64_t) 32 );
							break;

						case GZIPF_TEST_FILE_FUNCTION_GET_OFFSET:
							GZIPF_TEST_ASSERT_EQUAL_INT64(
							 "value_offset",
							 (int64_t) value_offset,
							 (int64_t) 0 );
							break;

						case GZIPF_TEST_FILE_FUNCTION_GET_UNCOMPRESSED_DATA_SIZE:
							GZIPF_TEST_ASSERT_EQUAL_UINT64(
							 "value_size64",
							 (uint64_t) value_size64,
							 (uint64_t) 36 );
							break;

						case GZIPF_TEST_FILE_FUNCTION_GET_NUMBER_OF_MEMBERS:
							GZIPF_TEST_ASSERT_EQUAL_INT(
							 "number_of_members",
							 number_of_members,
							 2 );
							break;

						case GZIPF_TEST_FILE_FUNCTION_GET_MEMBER_BY_INDEX:
							GZIPF_TEST_ASSERT_IS_NOT_NULL(
							 "member",
							 member );
							break;

						default:
							break;
					}
				}
				if( member != NULL )
				{
					result = libgzipf_member_free(
					          &member,
					          &error );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				if( file != NULL )
				{
					result = libgzipf_file_free(
					          &file,
					          &error );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				result = libbfio_handle_free(
				          &file_io_handle,
				          &error );

				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				if( triggered == 0 )
				{
					break;
				}
			}
			GZIPF_TEST_ASSERT_LESS_THAN_INT(
			 "attempts",
			 attempts,
			 128 );
		}
	}
	/* Clean up
	 */
	result = remove(
	          narrow_name );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	gzipf_test_reset_attempts_before_fail();

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( member != NULL )
	{
		libgzipf_member_free(
		 &member,
		 NULL );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	remove(
	 narrow_name );

	return( 0 );
}

#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

/* Tests the libgzipf_file functions with invalid internal values
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_invalid_internal_values(
     void )
{
	uint8_t buffer[ 16 ];

	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libgzipf_file_t *file                   = NULL;
	libgzipf_internal_file_t *internal_file = NULL;
	libgzipf_io_handle_t *io_handle         = NULL;
	ssize_t read_count                      = 0;
	int result                              = 0;

	result = gzipf_test_open_file_io_handle(
	          &file_io_handle,
	          gzipf_test_file_data2,
	          81,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_file_open_source(
	          &file,
	          file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file = (libgzipf_internal_file_t *) file;

	/* Test signal abort with a missing IO handle
	 */
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	result = libgzipf_file_signal_abort(
	          file,
	          &error );

	internal_file->io_handle = io_handle;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test read buffer with a current offset that is out of bounds
	 */
	internal_file->current_offset = -1;

	read_count = libgzipf_file_read_buffer(
	              file,
	              buffer,
	              16,
	              &error );

	internal_file->current_offset = 0;

	GZIPF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = gzipf_test_file_close_source(
	          &file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = gzipf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

#if defined( HAVE_GZIPF_TEST_MEMORY )

/* Tests reading a file with many members with malloc and realloc failing,
 * where the arrays and list of the file have to be resized
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_file_many_members_memory_failures(
     void )
{
	static uint8_t data[ 40 * 21 ];

	uint8_t member_data[ 21 ] = {
		0x1f, 0x8b, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x73, 0x04, 0x00, 0x8b, 0x9e, 0xd9,
		0xd3, 0x01, 0x00, 0x00, 0x00 };
	uint8_t empty_member_data[ 20 ] = {
		0x1f, 0x8b, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00 };
	uint8_t buffer[ 64 ];

	int failure_types[ 2 ]           = {
		GZIPF_TEST_FAILURE_TYPE_MALLOC,
		GZIPF_TEST_FAILURE_TYPE_REALLOC };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	const uint8_t *selected_member   = NULL;
	void *memcpy_result              = NULL;
	size_t data_size                 = 0;
	size_t member_data_size          = 0;
	ssize_t expected_read_count      = 0;
	ssize_t read_count               = 0;
	int attempts                     = 0;
	int member_index                 = 0;
	int member_type                  = 0;
	int result                       = 0;
	int triggered                    = 0;
	int type_index                   = 0;

	/* Test with members that contain 1 byte and with members without data
	 */
	for( member_type = 0;
	     member_type < 2;
	     member_type++ )
	{
		if( member_type == 0 )
		{
			selected_member     = member_data;
			member_data_size    = 21;
			expected_read_count = 40;
		}
		else
		{
			selected_member     = empty_member_data;
			member_data_size    = 20;
			expected_read_count = 0;
		}
		data_size = 40 * member_data_size;

		for( member_index = 0;
		     member_index < 40;
		     member_index++ )
		{
			memcpy_result = memory_copy(
			                 &( data[ member_index * member_data_size ] ),
			                 selected_member,
			                 member_data_size );

			GZIPF_TEST_ASSERT_IS_NOT_NULL(
			 "memcpy_result",
			 memcpy_result );
		}
		result = gzipf_test_open_file_io_handle(
		          &file_io_handle,
		          data,
		          data_size,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( type_index = 0;
		     type_index < 2;
		     type_index++ )
		{
			for( attempts = 0;
			     attempts < 1024;
			     attempts++ )
			{
				result = gzipf_test_file_open_source(
				          &file,
				          file_io_handle,
				          &error );

				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				gzipf_test_set_attempts_before_fail(
				 failure_types[ type_index ],
				 attempts );

				read_count = libgzipf_file_read_buffer(
				              file,
				              buffer,
				              64,
				              &error );

				triggered = ( gzipf_test_set_attempts_before_fail(
				               failure_types[ type_index ],
				               -1 ) == -1 );

				if( read_count == -1 )
				{
					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "triggered",
					 triggered,
					 1 );

					GZIPF_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );

					libcerror_error_free(
					 &error );
				}
				if( triggered == 0 )
				{
					GZIPF_TEST_ASSERT_EQUAL_SSIZE(
					 "read_count",
					 read_count,
					 expected_read_count );

					if( member_type == 0 )
					{
						result = memory_compare(
						          buffer,
						          "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA",
						          40 );

						GZIPF_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 0 );
					}
				}
				result = gzipf_test_file_close_source(
				          &file,
				          &error );

				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				if( triggered == 0 )
				{
					break;
				}
			}
			GZIPF_TEST_ASSERT_LESS_THAN_INT(
			 "attempts",
			 attempts,
			 1024 );
		}
		result = gzipf_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );
	}
	return( 1 );

on_error:
	gzipf_test_reset_attempts_before_fail();

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libgzipf_file_t *file            = NULL;
	system_character_t *source       = NULL;
	system_integer_t option          = 0;
	size_t string_length             = 0;
	int result                       = 0;

	while( ( option = gzipf_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( GZIPF_TEST_FILE_VERBOSE )
	libgzipf_notify_set_verbose(
	 1 );
	libgzipf_notify_set_stream(
	 stderr,
	 NULL );
#endif

	GZIPF_TEST_RUN(
	 "libgzipf_file_initialize",
	 gzipf_test_file_initialize );

	GZIPF_TEST_RUN(
	 "libgzipf_file_free",
	 gzipf_test_file_free );

	GZIPF_TEST_RUN(
	 "libgzipf_file_open_read_in_memory",
	 gzipf_test_file_open_read_in_memory );

	GZIPF_TEST_RUN(
	 "libgzipf_file_read_multiple_blocks",
	 gzipf_test_file_read_multiple_blocks );

	GZIPF_TEST_RUN(
	 "libgzipf_file_not_opened_and_empty_member",
	 gzipf_test_file_not_opened_and_empty_member );

	GZIPF_TEST_RUN(
	 "libgzipf_file_io_failures",
	 gzipf_test_file_io_failures );

#if defined( HAVE_GZIPF_TEST_MEMORY )

	GZIPF_TEST_RUN(
	 "libgzipf_file_many_members_memory_failures",
	 gzipf_test_file_many_members_memory_failures );

#endif

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

	GZIPF_TEST_RUN(
	 "libgzipf_file_invalid_internal_values",
	 gzipf_test_file_invalid_internal_values );

#endif

#if defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK )

	GZIPF_TEST_RUN(
	 "libgzipf_file_system_function_failures",
	 gzipf_test_file_system_function_failures );

#endif

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libgzipf_check_file_signature_file_io_handle(
		          file_io_handle,
		          &error );

		GZIPF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		result = gzipf_test_open_file_io_handle(
		          &file_io_handle,
		          gzipf_test_file_data1,
		          179,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( result != 0 )
	{
		if( source != NULL )
		{
			GZIPF_TEST_RUN_WITH_ARGS(
			 "libgzipf_file_open",
			 gzipf_test_file_open,
			 source );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

			GZIPF_TEST_RUN_WITH_ARGS(
			 "libgzipf_file_open_wide",
			 gzipf_test_file_open_wide,
			 source );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

			GZIPF_TEST_RUN_WITH_ARGS(
			 "libgzipf_file_open_file_io_handle",
			 gzipf_test_file_open_file_io_handle,
			 source );

			GZIPF_TEST_RUN_WITH_ARGS(
			 "libgzipf_file_open_close",
			 gzipf_test_file_open_close,
			 source );
		}
		GZIPF_TEST_RUN(
		 "libgzipf_file_open_memory",
		 gzipf_test_file_open_memory );

		GZIPF_TEST_RUN(
		 "libgzipf_file_close",
		 gzipf_test_file_close );

		/* Initialize file for tests
		 */
		result = gzipf_test_file_open_source(
		          &file,
		          file_io_handle,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		GZIPF_TEST_ASSERT_IS_NOT_NULL(
		 "file",
		 file );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_signal_abort",
		 gzipf_test_file_signal_abort,
		 file );

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_internal_file_open_read",
		 gzipf_test_internal_file_open_read,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_internal_file_read_functions",
		 gzipf_test_internal_file_read_functions,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_internal_file_read_buffer_from_file_io_handle",
		 gzipf_test_internal_file_read_buffer_from_file_io_handle,
		 file );

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_read_buffer",
		 gzipf_test_file_read_buffer,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_read_buffer_at_offset",
		 gzipf_test_file_read_buffer_at_offset,
		 file );

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )
		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_internal_file_seek_offset",
		 gzipf_test_internal_file_seek_offset,
		 file );
#endif

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_seek_offset",
		 gzipf_test_file_seek_offset,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_get_offset",
		 gzipf_test_file_get_offset,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_is_corrupted",
		 gzipf_test_file_is_corrupted,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_get_uncompressed_data_size",
		 gzipf_test_file_get_uncompressed_data_size,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_get_number_of_members",
		 gzipf_test_file_get_number_of_members,
		 file );

		GZIPF_TEST_RUN_WITH_ARGS(
		 "libgzipf_file_get_member_by_index",
		 gzipf_test_file_get_member_by_index,
		 file );

		/* Clean up
		 */
		result = gzipf_test_file_close_source(
		          &file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "file",
		 file );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	if( file_io_handle != NULL )
	{
		if( source == NULL )
		{
			result = gzipf_test_close_file_io_handle(
			          &file_io_handle,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		else
		{
			result = libbfio_handle_free(
			          &file_io_handle,
			          &error );

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		GZIPF_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file != NULL )
	{
		libgzipf_file_free(
		 &file,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

