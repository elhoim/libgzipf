/*
 * Tools gzipfinfo program test program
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
#include <types.h>

#if defined( HAVE_FCNTL_H )
#include <fcntl.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

/* The program main function is renamed with -Dmain, undo this for the test program
 */
#if defined( main )
#undef main
#endif

#if defined( wmain )
#undef wmain
#endif

#include "gzipf_test_function_hooks.h"
#include "gzipf_test_libcerror.h"
#include "gzipf_test_macros.h"
#include "gzipf_test_memory.h"
#include "gzipf_test_rwlock.h"
#include "gzipf_test_unused.h"

#if !defined( WINAPI ) && defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

#define GZIPF_TEST_TOOLS_GZIPFINFO	1

#include "../gzipftools/gzipftools_getopt.h"
#include "../gzipftools/gzipftools_signal.h"
#include "../gzipftools/info_handle.h"
#include "../libgzipf/libgzipf_file.h"

extern info_handle_t *gzipfinfo_info_handle;

extern int gzipfinfo_abort;

void gzipfinfo_signal_handler(
      gzipftools_signal_t signal );

int gzipfinfo_main(
     int argc,
     char * const argv[] );

uint8_t gzipf_test_tools_gzipfinfo_gzip_data[ 72 ] = {
	0x1f, 0x8b, 0x08, 0x09, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03, 0x6f, 0x6e, 0x65, 0x2e, 0x74, 0x78,
	0x74, 0x00, 0x01, 0x07, 0x00, 0xf8, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x05, 0x6f,
	0x57, 0xde, 0x07, 0x00, 0x00, 0x00, 0x1f, 0x8b, 0x08, 0x08, 0xd8, 0x16, 0x14, 0x50, 0x00, 0x03,
	0x74, 0x77, 0x6f, 0x2e, 0x74, 0x78, 0x74, 0x00, 0x2b, 0xcf, 0x2f, 0xca, 0x49, 0x51, 0x04, 0x00,
	0xe8, 0x98, 0x84, 0x71, 0x06, 0x00, 0x00, 0x00 };

/* Writes a test file
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_write_file(
     const char *filename,
     size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               gzipf_test_tools_gzipfinfo_gzip_data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == data_size );
}

#define GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME		"gzipf_test_tools_gzipfinfo.tmp"
#define GZIPF_TEST_TOOLS_GZIPFINFO_OUTPUT_FILENAME	"gzipf_test_tools_gzipfinfo_output.tmp"
#define GZIPF_TEST_TOOLS_GZIPFINFO_DAMAGED_FILENAME	"gzipf_test_tools_gzipfinfo_damaged.tmp"

/* The file descriptors of the original standard output and error output
 */
int gzipf_test_tools_gzipfinfo_saved_stdout = -1;
int gzipf_test_tools_gzipfinfo_saved_stderr = -1;

/* Redirects the standard output and error output of the program to a file
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_redirect_output(
     void )
{
	int file_descriptor = 0;

	fflush(
	 stdout );
	fflush(
	 stderr );

	file_descriptor = open(
	                   GZIPF_TEST_TOOLS_GZIPFINFO_OUTPUT_FILENAME,
	                   O_WRONLY | O_CREAT | O_TRUNC,
	                   0600 );

	if( file_descriptor == -1 )
	{
		return( 0 );
	}
	/* The signal handler closes file descriptor 0, hence do not use it for the copies
	 */
	gzipf_test_tools_gzipfinfo_saved_stdout = fcntl(
	                                          1,
	                                          F_DUPFD,
	                                          3 );

	gzipf_test_tools_gzipfinfo_saved_stderr = fcntl(
	                                          2,
	                                          F_DUPFD,
	                                          3 );

	if( ( gzipf_test_tools_gzipfinfo_saved_stdout == -1 )
	 || ( gzipf_test_tools_gzipfinfo_saved_stderr == -1 ) )
	{
		close(
		 file_descriptor );

		return( 0 );
	}
	dup2(
	 file_descriptor,
	 1 );
	dup2(
	 file_descriptor,
	 2 );
	close(
	 file_descriptor );

	return( 1 );
}

/* Restores the standard output and error output of the program
 */
void gzipf_test_tools_gzipfinfo_restore_output(
      void )
{
	fflush(
	 stdout );
	fflush(
	 stderr );

	dup2(
	 gzipf_test_tools_gzipfinfo_saved_stdout,
	 1 );
	dup2(
	 gzipf_test_tools_gzipfinfo_saved_stderr,
	 2 );
	close(
	 gzipf_test_tools_gzipfinfo_saved_stdout );
	close(
	 gzipf_test_tools_gzipfinfo_saved_stderr );
}

/* Runs the main function of gzipfinfo
 * Returns the exit status
 */
int gzipf_test_tools_gzipfinfo_run(
     const char *option,
     const char *source )
{
	char *argv[ 4 ];

	int argc   = 0;
	int result = 0;

	argv[ argc++ ] = (char *) "gzipfinfo";

	if( option != NULL )
	{
		argv[ argc++ ] = (char *) option;
	}
	if( source != NULL )
	{
		argv[ argc++ ] = (char *) source;
	}
	argv[ argc ] = NULL;

	/* Restart parsing the command line options
	 */
	optind = 1;

	gzipfinfo_info_handle = NULL;

	if( gzipf_test_tools_gzipfinfo_redirect_output() != 1 )
	{
		return( -1 );
	}
	result = gzipfinfo_main(
	          argc,
	          argv );

	gzipf_test_tools_gzipfinfo_restore_output();

	return( result );
}

/* Tests the gzipfinfo main function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_main(
     void )
{
	int result = 0;

	result = gzipf_test_tools_gzipfinfo_run(
	          NULL,
	          GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "gzipfinfo_info_handle",
	 gzipfinfo_info_handle );

	result = gzipf_test_tools_gzipfinfo_run(
	          "-h",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = gzipf_test_tools_gzipfinfo_run(
	          "-V",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = gzipf_test_tools_gzipfinfo_run(
	          "-Z",
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = gzipf_test_tools_gzipfinfo_run(
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	/* Test a source file that cannot be opened
	 */
	result = gzipf_test_tools_gzipfinfo_run(
	          "-v",
	          "gzipf_test_tools_gzipfinfo_missing.tmp" );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	/* Test a source file with a checksum mismatch, which cannot be printed
	 */
	result = gzipf_test_tools_gzipfinfo_run(
	          NULL,
	          GZIPF_TEST_TOOLS_GZIPFINFO_DAMAGED_FILENAME );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "gzipfinfo_info_handle",
	 gzipfinfo_info_handle );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( GZIPF_TEST_FUNCTION_HOOKS )

/* Tests the gzipfinfo main function with initialization functions failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_main_initialization_failures(
     void )
{
	int attempts = 0;
	int result   = 0;

	/* Test with setting the buffering of stdout and of stderr failing
	 */
	for( attempts = 0;
	     attempts < 2;
	     attempts++ )
	{
		gzipf_test_setvbuf_attempts_before_fail = attempts;

		result = gzipf_test_tools_gzipfinfo_run(
		          NULL,
		          GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );

		if( gzipf_test_setvbuf_attempts_before_fail != -1 )
		{
			gzipf_test_setvbuf_attempts_before_fail = -1;
		}
		else
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_FAILURE );
		}
	}
	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( GZIPF_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_GZIPF_TEST_MEMORY )

/* Tests the gzipfinfo main function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_main_malloc_failures(
     void )
{
	int attempts  = 0;
	int result    = 0;
	int triggered = 0;

	for( attempts = 0;
	     attempts < 128;
	     attempts++ )
	{
		gzipf_test_malloc_attempts_before_fail = attempts;

		result = gzipf_test_tools_gzipfinfo_run(
		          NULL,
		          GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );

		triggered = ( gzipf_test_malloc_attempts_before_fail == -1 );

		gzipf_test_malloc_attempts_before_fail = -1;

		if( triggered == 0 )
		{
			GZIPF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 EXIT_SUCCESS );

			break;
		}
	}
	GZIPF_TEST_ASSERT_LESS_THAN_INT(
	 "attempts",
	 attempts,
	 128 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_GZIPF_TEST_MEMORY ) */

#if defined( HAVE_GZIPF_TEST_RWLOCK )

/* Tests the gzipfinfo main function with closing and freeing the info handle failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_main_close_failures(
     void )
{
	int failure_types[ 2 ] = {
		GZIPF_TEST_FAILURE_TYPE_RWLOCK_UNLOCK,
		GZIPF_TEST_FAILURE_TYPE_RWLOCK_DESTROY };

	int failure_type       = 0;
	int number_of_calls    = 0;
	int result             = 0;
	int type_index         = 0;

	/* The last release of a read/write lock for writing is that of close
	 * and the last destroy of a read/write lock is part of freeing the info handle
	 */
	for( type_index = 0;
	     type_index < 2;
	     type_index++ )
	{
		failure_type = failure_types[ type_index ];

		gzipf_test_set_attempts_before_fail(
		 failure_type,
		 100000 );

		result = gzipf_test_tools_gzipfinfo_run(
		          NULL,
		          GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );

		number_of_calls = 100000 - gzipf_test_set_attempts_before_fail(
		                            failure_type,
		                            -1 );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_SUCCESS );

		GZIPF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_calls",
		 number_of_calls,
		 0 );

		gzipf_test_set_attempts_before_fail(
		 failure_type,
		 number_of_calls - 1 );

		result = gzipf_test_tools_gzipfinfo_run(
		          NULL,
		          GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );

		gzipf_test_set_attempts_before_fail(
		 failure_type,
		 -1 );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );
	}
	return( 1 );

on_error:
	gzipf_test_reset_attempts_before_fail();

	return( 0 );
}

#endif /* defined( HAVE_GZIPF_TEST_RWLOCK ) */

/* Tests the gzipfinfo signal handler
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfinfo_signal_handler(
     void )
{
	libcerror_error_t *error                = NULL;
	libgzipf_internal_file_t *internal_file = NULL;
	libgzipf_io_handle_t *io_handle         = NULL;
	int result                              = 0;

	/* Test without an info handle, this closes stdin
	 */
	gzipfinfo_info_handle = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_gzipfinfo_redirect_output(),
	 1 );

	gzipfinfo_signal_handler(
	 0 );

	gzipf_test_tools_gzipfinfo_restore_output();

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "gzipfinfo_abort",
	 gzipfinfo_abort,
	 1 );

	result = info_handle_initialize(
	          &gzipfinfo_info_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with stdin already closed
	 */
	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_gzipfinfo_redirect_output(),
	 1 );

	gzipfinfo_signal_handler(
	 0 );

	gzipf_test_tools_gzipfinfo_restore_output();

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "gzipfinfo_info_handle->abort",
	 gzipfinfo_info_handle->abort,
	 1 );

	/* Test with an info handle that cannot be signalled to abort
	 */
	internal_file            = (libgzipf_internal_file_t *) gzipfinfo_info_handle->input_file;
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_gzipfinfo_redirect_output(),
	 1 );

	gzipfinfo_signal_handler(
	 0 );

	gzipf_test_tools_gzipfinfo_restore_output();

	result = info_handle_signal_abort(
	          gzipfinfo_info_handle,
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

	result = info_handle_free(
	          &gzipfinfo_info_handle,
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
	if( gzipfinfo_info_handle != NULL )
	{
		info_handle_free(
		 &gzipfinfo_info_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* !defined( WINAPI ) && defined( __GNUC__ ) && !defined( LIBGZIPF_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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
	GZIPF_TEST_UNREFERENCED_PARAMETER( argc )
	GZIPF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( GZIPF_TEST_TOOLS_GZIPFINFO )

	if( gzipf_test_tools_gzipfinfo_write_file(
	     GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME,
	     72 ) != 1 )
	{
		goto on_error;
	}
	gzipf_test_tools_gzipfinfo_gzip_data[ 30 ] ^= 0xff;

	if( gzipf_test_tools_gzipfinfo_write_file(
	     GZIPF_TEST_TOOLS_GZIPFINFO_DAMAGED_FILENAME,
	     38 ) != 1 )
	{
		goto on_error;
	}
	GZIPF_TEST_RUN(
	 "gzipfinfo main",
	 gzipf_test_tools_gzipfinfo_main );

#if defined( GZIPF_TEST_FUNCTION_HOOKS )

	GZIPF_TEST_RUN(
	 "gzipfinfo main initialization failures",
	 gzipf_test_tools_gzipfinfo_main_initialization_failures );

#endif
#if defined( HAVE_GZIPF_TEST_MEMORY )

	GZIPF_TEST_RUN(
	 "gzipfinfo main malloc failures",
	 gzipf_test_tools_gzipfinfo_main_malloc_failures );

#endif
#if defined( HAVE_GZIPF_TEST_RWLOCK )

	GZIPF_TEST_RUN(
	 "gzipfinfo main close failures",
	 gzipf_test_tools_gzipfinfo_main_close_failures );

#endif
	GZIPF_TEST_RUN(
	 "gzipfinfo_signal_handler",
	 gzipf_test_tools_gzipfinfo_signal_handler );

	remove(
	 GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );
	remove(
	 GZIPF_TEST_TOOLS_GZIPFINFO_DAMAGED_FILENAME );
	remove(
	 GZIPF_TEST_TOOLS_GZIPFINFO_OUTPUT_FILENAME );

#endif /* defined( GZIPF_TEST_TOOLS_GZIPFINFO ) */

	return( EXIT_SUCCESS );

#if defined( GZIPF_TEST_TOOLS_GZIPFINFO )

on_error:
	remove(
	 GZIPF_TEST_TOOLS_GZIPFINFO_FILENAME );
	remove(
	 GZIPF_TEST_TOOLS_GZIPFINFO_DAMAGED_FILENAME );
	remove(
	 GZIPF_TEST_TOOLS_GZIPFINFO_OUTPUT_FILENAME );

	return( EXIT_FAILURE );

#endif
}

