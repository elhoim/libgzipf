/*
 * Tools mount_fuse functions test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

#include <stdio.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "gzipf_test_libcerror.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_rwlock.h"
#include "gzipf_test_unused.h"

#include "../gzipftools/gzipftools_libcdata.h"
#include "../gzipftools/mount_fuse.h"
#include "../gzipftools/mount_handle.h"
#include "../libgzipf/libgzipf_file.h"

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

#define GZIPF_TEST_TOOLS_MOUNT_FUSE_FILENAME	"gzipf_test_tools_mount_fuse.tmp"

/* The mount handle used by the mount fuse functions
 */
mount_handle_t *gzipfmount_mount_handle = NULL;

uint8_t gzipf_test_tools_mount_fuse_gzip_data[ 72 ] = {
	0x1f, 0x8b, 0x08, 0x09, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03, 0x6f, 0x6e, 0x65, 0x2e, 0x74, 0x78,
	0x74, 0x00, 0x01, 0x07, 0x00, 0xf8, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x05, 0x6f,
	0x57, 0xde, 0x07, 0x00, 0x00, 0x00, 0x1f, 0x8b, 0x08, 0x08, 0xd8, 0x16, 0x14, 0x50, 0x00, 0x03,
	0x74, 0x77, 0x6f, 0x2e, 0x74, 0x78, 0x74, 0x00, 0x2b, 0xcf, 0x2f, 0xca, 0x49, 0x51, 0x04, 0x00,
	0xe8, 0x98, 0x84, 0x71, 0x06, 0x00, 0x00, 0x00 };

/* The names of the directory entries passed to the filler function
 */
char gzipf_test_tools_mount_fuse_names[ 64 ];

/* The number of calls of the filler function before it reports that the buffer is full
 */
int gzipf_test_tools_mount_fuse_filler_calls_before_full = -1;

/* Directory entry filler function
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
int gzipf_test_tools_mount_fuse_filler(
     void *buffer GZIPF_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info GZIPF_TEST_ATTRIBUTE_UNUSED,
     off_t offset GZIPF_TEST_ATTRIBUTE_UNUSED,
     enum fuse_fill_dir_flags flags GZIPF_TEST_ATTRIBUTE_UNUSED )
#else
int gzipf_test_tools_mount_fuse_filler(
     void *buffer GZIPF_TEST_ATTRIBUTE_UNUSED,
     const char *name,
     const mount_fuse_stat_t *stat_info GZIPF_TEST_ATTRIBUTE_UNUSED,
     off_t offset GZIPF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	size_t name_length  = 0;
	size_t names_length = 0;

	GZIPF_TEST_UNREFERENCED_PARAMETER( buffer )
	GZIPF_TEST_UNREFERENCED_PARAMETER( stat_info )
	GZIPF_TEST_UNREFERENCED_PARAMETER( offset )

#if defined( HAVE_LIBFUSE3 )
	GZIPF_TEST_UNREFERENCED_PARAMETER( flags )
#endif

	if( gzipf_test_tools_mount_fuse_filler_calls_before_full == 0 )
	{
		return( 1 );
	}
	else if( gzipf_test_tools_mount_fuse_filler_calls_before_full > 0 )
	{
		gzipf_test_tools_mount_fuse_filler_calls_before_full--;
	}
	name_length  = narrow_string_length(
	                name );
	names_length = narrow_string_length(
	                gzipf_test_tools_mount_fuse_names );

	if( ( names_length + name_length + 2 ) <= 64 )
	{
		memory_copy(
		 &( gzipf_test_tools_mount_fuse_names[ names_length ] ),
		 name,
		 name_length );

		gzipf_test_tools_mount_fuse_names[ names_length + name_length ]     = '|';
		gzipf_test_tools_mount_fuse_names[ names_length + name_length + 1 ] = 0;
	}
	return( 0 );
}

/* Calls the mount_fuse_readdir function
 * Returns the result of the function
 */
int gzipf_test_tools_mount_fuse_call_readdir(
     const char *path,
     struct fuse_file_info *file_info )
{
	gzipf_test_tools_mount_fuse_names[ 0 ] = 0;

#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         &gzipf_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         (enum fuse_readdir_flags) 0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         NULL,
	         &gzipf_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Calls the mount_fuse_getattr function
 * Returns the result of the function
 */
int gzipf_test_tools_mount_fuse_call_getattr(
     const char *path,
     mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Creates the mount handle and opens the test file
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_fuse_open_mount_handle(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = mount_handle_initialize(
	          &gzipfmount_mount_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_path_prefix(
	          gzipfmount_mount_handle,
	          _SYSTEM_STRING( "/gzipf" ),
	          7,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          gzipfmount_mount_handle,
	          _SYSTEM_STRING( GZIPF_TEST_TOOLS_MOUNT_FUSE_FILENAME ),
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
	return( 0 );
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_fuse_set_stat_info(
     void )
{
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	memory_set(
	 &stat_info,
	 0,
	 sizeof( mount_fuse_stat_t ) );

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          13,
	          0x8124,
	          1000000000,
	          2000000000,
	          3000000000LL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 13 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_mode",
	 (int) stat_info.st_mode,
	 0x8124 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 2 );

	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 3 );

#endif /* !defined( __APPLE__ ) */

	/* Test a directory, which has 2 links
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          0,
	          0,
	          0,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( __APPLE__ )
	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 2 );
#endif

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0x416d,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x8124,
	          0,
	          0,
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

	result = mount_fuse_filldir(
	          NULL,
	          NULL,
	          ".",
	          &stat_info,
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

/* Tests the mount_fuse file and directory functions
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_fuse_operations(
     void )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	char buffer[ 32 ];

	int calls_before_full = 0;
	int result            = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_mount_fuse_open_mount_handle(),
	 1 );

	file_info.flags = O_RDONLY;

	/* Test open, read and release
	 */
	result = mount_fuse_open(
	          "/gzipf1",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error case where the file handle is already set
	 */
	result = mount_fuse_open(
	          "/gzipf1",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/gzipf1",
	          buffer,
	          32,
	          0,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 13 );

	result = memory_compare(
	          buffer,
	          "Hello, world!",
	          13 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_read(
	          "/gzipf1",
	          buffer,
	          32,
	          -1,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          32,
	          0,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/gzipf1",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/gzipf1",
	          buffer,
	          32,
	          0,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/gzipf1",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	GZIPF_TEST_ASSERT_EQUAL_UINT64(
	 "file_info.fh",
	 (uint64_t) file_info.fh,
	 (uint64_t) 0 );

	result = mount_fuse_read(
	          "/gzipf1",
	          buffer,
	          32,
	          0,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/gzipf1",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test error cases of open
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/gzipf1",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/bogus",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/gzipf1",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	/* Test opendir, readdir and releasedir
	 */
	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          gzipf_test_tools_mount_fuse_names,
	          ".|..|gzipf1|",
	          13 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test readdir with a buffer that is full at the first, second and third entry
	 */
	for( calls_before_full = 0;
	     calls_before_full < 3;
	     calls_before_full++ )
	{
		gzipf_test_tools_mount_fuse_filler_calls_before_full = calls_before_full;

		result = gzipf_test_tools_mount_fuse_call_readdir(
		          "/",
		          &file_info );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	gzipf_test_tools_mount_fuse_filler_calls_before_full = -1;

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          NULL,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/bogus",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test getattr
	 */
	result = gzipf_test_tools_mount_fuse_call_getattr(
	          "/gzipf1",
	          &stat_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if !defined( __APPLE__ )
	GZIPF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 13 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "stat_info.st_nlink",
	 (int) stat_info.st_nlink,
	 1 );
#endif

	result = gzipf_test_tools_mount_fuse_call_getattr(
	          "/bogus",
	          &stat_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = gzipf_test_tools_mount_fuse_call_getattr(
	          NULL,
	          &stat_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = gzipf_test_tools_mount_fuse_call_getattr(
	          "/gzipf1",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test destroy
	 */
	mount_fuse_destroy(
	 NULL );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "gzipfmount_mount_handle",
	 gzipfmount_mount_handle );

	return( 1 );

on_error:
	gzipf_test_tools_mount_fuse_filler_calls_before_full = -1;

	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/gzipf1",
		 &file_info );
	}
	if( gzipfmount_mount_handle != NULL )
	{
		mount_fuse_destroy(
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK )

/* Tests the mount_fuse functions with memory and read/write lock functions failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_fuse_system_function_failures(
     void )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	char buffer[ 32 ];

	int attempts       = 0;
	int failure_type   = 0;
	int function_index = 0;
	int result         = 0;
	int triggered      = 0;

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	for( function_index = 0;
	     function_index < 4;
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
			for( attempts = 0;
			     attempts < 128;
			     attempts++ )
			{
				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 gzipf_test_tools_mount_fuse_open_mount_handle(),
				 1 );

				memory_set(
				 &file_info,
				 0,
				 sizeof( struct fuse_file_info ) );

				file_info.flags = O_RDONLY;

				if( function_index == 1 )
				{
					result = mount_fuse_open(
					          "/gzipf1",
					          &file_info );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				else if( function_index == 2 )
				{
					result = mount_fuse_opendir(
					          "/",
					          &file_info );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				errno = ENOMEM;

				gzipf_test_set_attempts_before_fail(
				 failure_type,
				 attempts );

				switch( function_index )
				{
					case 0:
						result = mount_fuse_open(
						          "/gzipf1",
						          &file_info );
						break;

					case 1:
						result = mount_fuse_read(
						          "/gzipf1",
						          buffer,
						          32,
						          0,
						          &file_info );

						if( result == 13 )
						{
							result = memory_compare(
							          buffer,
							          "Hello, world!",
							          13 );
						}
						break;

					case 2:
						result = gzipf_test_tools_mount_fuse_call_readdir(
						          "/",
						          &file_info );
						break;

					default:
						result = gzipf_test_tools_mount_fuse_call_getattr(
						          "/gzipf1",
						          &stat_info );
						break;
				}
				triggered = ( gzipf_test_set_attempts_before_fail(
				               failure_type,
				               -1 ) == -1 );

				if( triggered == 0 )
				{
					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				if( file_info.fh != 0 )
				{
					result = mount_fuse_release(
					          "/gzipf1",
					          &file_info );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				mount_fuse_destroy(
				 NULL );

				GZIPF_TEST_ASSERT_IS_NULL(
				 "gzipfmount_mount_handle",
				 gzipfmount_mount_handle );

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
	return( 1 );

on_error:
	gzipf_test_reset_attempts_before_fail();

	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/gzipf1",
		 &file_info );
	}
	if( gzipfmount_mount_handle != NULL )
	{
		mount_fuse_destroy(
		 NULL );
	}
	return( 0 );
}

/* Tests the mount handle signal abort and close functions with system functions failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_fuse_mount_handle_failures(
     void )
{
	libcerror_error_t *error = NULL;
	int attempts             = 0;
	int failure_type         = 0;
	int function_index       = 0;
	int result               = 0;
	int triggered            = 0;

	for( function_index = 0;
	     function_index < 2;
	     function_index++ )
	{
		for( failure_type = 0;
		     failure_type < GZIPF_TEST_NUMBER_OF_FAILURE_TYPES;
		     failure_type++ )
		{
			for( attempts = 0;
			     attempts < 128;
			     attempts++ )
			{
				GZIPF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 gzipf_test_tools_mount_fuse_open_mount_handle(),
				 1 );

				gzipf_test_set_attempts_before_fail(
				 failure_type,
				 attempts );

				if( function_index == 0 )
				{
					result = mount_handle_signal_abort(
					          gzipfmount_mount_handle,
					          &error );
				}
				else
				{
					result = mount_handle_close(
					          gzipfmount_mount_handle,
					          &error );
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
				if( function_index == 0 )
				{
					result = mount_handle_close(
					          gzipfmount_mount_handle,
					          &error );

					GZIPF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 0 );
				}
				result = mount_handle_free(
				          &gzipfmount_mount_handle,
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
	return( 1 );

on_error:
	gzipf_test_reset_attempts_before_fail();

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( gzipfmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &gzipfmount_mount_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK ) */

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

/* Tests the mount_fuse functions with file entries of which values cannot be retrieved
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_mount_fuse_invalid_file_entries(
     void )
{
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error                    = NULL;
	libgzipf_file_t *gzipf_file                 = NULL;
	libgzipf_file_t *unopened_file              = NULL;
	libgzipf_internal_file_t *internal_file     = NULL;
	mount_file_entry_t *file_entry              = NULL;
	mount_file_system_t *file_system            = NULL;
	mount_file_system_t *many_files_file_system = NULL;
	size64_t uncompressed_data_size             = 0;
	int file_index                              = 0;
	int result                                  = 0;

#if defined( HAVE_GZIPF_TEST_MEMORY )
	int attempts                                = 0;
	int number_of_failures                      = 0;
	int number_of_triggered                     = 0;
#endif

	memory_set(
	 &file_info,
	 0,
	 sizeof( struct fuse_file_info ) );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_mount_fuse_open_mount_handle(),
	 1 );

	result = mount_fuse_opendir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_system_get_file_by_index(
	          gzipfmount_mount_handle->file_system,
	          0,
	          &gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a file with a size that does not fit in the stat info
	 */
	result = libgzipf_file_get_uncompressed_data_size(
	          gzipf_file,
	          &uncompressed_data_size,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file                         = (libgzipf_internal_file_t *) gzipf_file;
	internal_file->uncompressed_data_size = (size64_t) UINT64_MAX;

	result = gzipf_test_tools_mount_fuse_call_getattr(
	          "/gzipf1",
	          &stat_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	internal_file->uncompressed_data_size = uncompressed_data_size;

	/* Test a file that was not opened, of which the size cannot be retrieved
	 */
	result = libgzipf_file_initialize(
	          &unopened_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_array_set_entry_by_index(
	          gzipfmount_mount_handle->file_system->files_array,
	          0,
	          (intptr_t *) unopened_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_tools_mount_fuse_call_getattr(
	          "/gzipf1",
	          &stat_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test a missing file in the file system
	 */
	result = libcdata_array_set_entry_by_index(
	          gzipfmount_mount_handle->file_system->files_array,
	          0,
	          NULL,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = libcdata_array_set_entry_by_index(
	          gzipfmount_mount_handle->file_system->files_array,
	          0,
	          (intptr_t *) gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libgzipf_file_free(
	          &unopened_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test a directory of which the access time cannot be retrieved
	 */
	file_entry              = (mount_file_entry_t *) file_info.fh;
	file_system             = file_entry->file_system;
	file_entry->file_system = NULL;

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	file_entry->file_system = file_system;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	/* Test a root directory with more than 999 files, the files are only counted
	 */
	result = mount_file_system_initialize(
	          &many_files_file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( file_index = 0;
	     file_index < 1000;
	     file_index++ )
	{
		result = mount_file_system_append_file(
		          many_files_file_system,
		          gzipf_file,
		          &error );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	file_system             = file_entry->file_system;
	file_entry->file_system = many_files_file_system;

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/",
	          &file_info );

	file_entry->file_system = file_system;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_file_system_free(
	          &many_files_file_system,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	/* Test readdir with memcpy failing while copying the names
	 */
	for( attempts = 0;
	     attempts < 16;
	     attempts++ )
	{
		gzipf_test_memcpy_attempts_before_fail = attempts;

		result = gzipf_test_tools_mount_fuse_call_readdir(
		          "/",
		          &file_info );

		if( gzipf_test_memcpy_attempts_before_fail != -1 )
		{
			gzipf_test_memcpy_attempts_before_fail = -1;

			break;
		}
		number_of_triggered++;

		/* A failing memcpy of the filler function has no effect on the result
		 */
		if( result != 0 )
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -EIO );

			number_of_failures++;
		}
	}
	/* The memory functions cannot be made to fail in all environments
	 */
	if( number_of_triggered > 0 )
	{
		GZIPF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_failures",
		 number_of_failures,
		 0 );
	}
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Test readdir of a file, which has a parent file entry
	 */
	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/gzipf1",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	gzipf_test_tools_mount_fuse_filler_calls_before_full = 1;

	result = gzipf_test_tools_mount_fuse_call_readdir(
	          "/gzipf1",
	          &file_info );

	gzipf_test_tools_mount_fuse_filler_calls_before_full = -1;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#if defined( HAVE_GZIPF_TEST_MEMORY )
	number_of_failures  = 0;
	number_of_triggered = 0;

	for( attempts = 0;
	     attempts < 16;
	     attempts++ )
	{
		gzipf_test_malloc_attempts_before_fail = attempts;

		result = gzipf_test_tools_mount_fuse_call_readdir(
		          "/gzipf1",
		          &file_info );

		if( gzipf_test_malloc_attempts_before_fail != -1 )
		{
			gzipf_test_malloc_attempts_before_fail = -1;

			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			break;
		}
		number_of_triggered++;

		/* Count the failures that are reported as an IO error, such as
		 * that of retrieving the parent file entry
		 */
		if( result == -EIO )
		{
			number_of_failures++;
		}
	}
	/* The memory functions cannot be made to fail in all environments
	 */
	if( number_of_triggered > 0 )
	{
		GZIPF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_failures",
		 number_of_failures,
		 0 );
	}
#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

	/* Test closing a mount handle without a file system
	 */
	file_system                          = gzipfmount_mount_handle->file_system;
	gzipfmount_mount_handle->file_system = NULL;

	mount_fuse_destroy(
	 NULL );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "gzipfmount_mount_handle",
	 gzipfmount_mount_handle );

	gzipfmount_mount_handle->file_system = file_system;

	result = mount_fuse_releasedir(
	          "/",
	          &file_info );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "gzipfmount_mount_handle",
	 gzipfmount_mount_handle );

	return( 1 );

on_error:
	gzipf_test_tools_mount_fuse_filler_calls_before_full = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( many_files_file_system != NULL )
	{
		mount_file_system_free(
		 &many_files_file_system,
		 NULL );
	}
	if( unopened_file != NULL )
	{
		/* Restore the file in the file system that was replaced
		 */
		libcdata_array_set_entry_by_index(
		 gzipfmount_mount_handle->file_system->files_array,
		 0,
		 (intptr_t *) gzipf_file,
		 NULL );
		libgzipf_file_free(
		 &unopened_file,
		 NULL );
	}
	if( file_info.fh != 0 )
	{
		mount_fuse_release(
		 "/gzipf1",
		 &file_info );
	}
	if( gzipfmount_mount_handle != NULL )
	{
		mount_fuse_destroy(
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) */

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc GZIPF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] GZIPF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc GZIPF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] GZIPF_TEST_ATTRIBUTE_UNUSED )
#endif
{
#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )
	FILE *file_stream  = NULL;
	size_t write_count = 0;
#endif

	GZIPF_TEST_UNREFERENCED_PARAMETER( argc )
	GZIPF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

	file_stream = file_stream_open(
	               GZIPF_TEST_TOOLS_MOUNT_FUSE_FILENAME,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	GZIPF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               gzipf_test_tools_mount_fuse_gzip_data,
	               72 );

	file_stream_close(
	 file_stream );

	GZIPF_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 (size_t) 72 );

	GZIPF_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 gzipf_test_tools_mount_fuse_set_stat_info );

	GZIPF_TEST_RUN(
	 "mount_fuse_operations",
	 gzipf_test_tools_mount_fuse_operations );

#if defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT )

	GZIPF_TEST_RUN(
	 "mount_fuse_invalid_file_entries",
	 gzipf_test_tools_mount_fuse_invalid_file_entries );

#endif

#if defined( HAVE_GZIPF_TEST_MEMORY ) || defined( HAVE_GZIPF_TEST_RWLOCK )

	GZIPF_TEST_RUN(
	 "mount_fuse_system_function_failures",
	 gzipf_test_tools_mount_fuse_system_function_failures );

	GZIPF_TEST_RUN(
	 "mount_fuse_mount_handle_failures",
	 gzipf_test_tools_mount_fuse_mount_handle_failures );

#endif

	remove(
	 GZIPF_TEST_TOOLS_MOUNT_FUSE_FILENAME );

#endif /* defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE )

on_error:
	remove(
	 GZIPF_TEST_TOOLS_MOUNT_FUSE_FILENAME );

	return( EXIT_FAILURE );

#endif
}

