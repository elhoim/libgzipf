/*
 * Tools gzipfmount program test program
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

#include "../gzipftools/mount_fuse.h"

/* The test program replaces functions of libfuse, as of version 3.17 fuse_new is an inline function in fuse.h
 */
#if defined( HAVE_LIBFUSE3 ) && ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 ) && defined( __GNUC__ ) && !defined( WINAPI ) && !defined( LIBGZIPF_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER )

#define GZIPF_TEST_TOOLS_GZIPFMOUNT	1

#include "../gzipftools/gzipftools_getopt.h"
#include "../gzipftools/gzipftools_signal.h"
#include "../gzipftools/mount_handle.h"
#include "../libgzipf/libgzipf_file.h"

extern mount_handle_t *gzipfmount_mount_handle;

extern int gzipfmount_abort;

void gzipfmount_signal_handler(
      gzipftools_signal_t signal );

int gzipfmount_main(
     int argc,
     char * const argv[] );

uint8_t gzipf_test_tools_gzipfmount_gzip_data[ 72 ] = {
	0x1f, 0x8b, 0x08, 0x09, 0xd7, 0x16, 0x14, 0x50, 0x00, 0x03, 0x6f, 0x6e, 0x65, 0x2e, 0x74, 0x78,
	0x74, 0x00, 0x01, 0x07, 0x00, 0xf8, 0xff, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x2c, 0x20, 0x05, 0x6f,
	0x57, 0xde, 0x07, 0x00, 0x00, 0x00, 0x1f, 0x8b, 0x08, 0x08, 0xd8, 0x16, 0x14, 0x50, 0x00, 0x03,
	0x74, 0x77, 0x6f, 0x2e, 0x74, 0x78, 0x74, 0x00, 0x2b, 0xcf, 0x2f, 0xca, 0x49, 0x51, 0x04, 0x00,
	0xe8, 0x98, 0x84, 0x71, 0x06, 0x00, 0x00, 0x00 };

/* Writes a test file
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfmount_write_file(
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
	               gzipf_test_tools_gzipfmount_gzip_data,
	               data_size );

	if( file_stream_close(
	     file_stream ) != 0 )
	{
		return( 0 );
	}
	return( write_count == data_size );
}

#define GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME		"gzipf_test_tools_gzipfmount.tmp"
#define GZIPF_TEST_TOOLS_GZIPFMOUNT_OUTPUT_FILENAME	"gzipf_test_tools_gzipfmount_output.tmp"

/* The functions of libfuse that can be made to fail
 */
enum GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTIONS
{
	GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_NONE,
	GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_MOUNT,
	GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_DAEMONIZE,
	GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_LOOP
};

/* The function of libfuse that fails
 */
int gzipf_test_tools_gzipfmount_failing_fuse_function = GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_NONE;

/* The number of calls of fuse_loop and fuse_destroy
 */
int gzipf_test_tools_gzipfmount_number_of_fuse_loops    = 0;
int gzipf_test_tools_gzipfmount_number_of_fuse_destroys = 0;

/* The following functions replace those of libfuse so that nothing is mounted
 */
int fuse_opt_add_arg(
     struct fuse_args *args GZIPF_TEST_ATTRIBUTE_UNUSED,
     const char *argument GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( args )
	GZIPF_TEST_UNREFERENCED_PARAMETER( argument )

	return( 0 );
}

struct fuse *fuse_new(
              struct fuse_args *args GZIPF_TEST_ATTRIBUTE_UNUSED,
              const struct fuse_operations *operations GZIPF_TEST_ATTRIBUTE_UNUSED,
              size_t operations_size GZIPF_TEST_ATTRIBUTE_UNUSED,
              void *private_data )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( args )
	GZIPF_TEST_UNREFERENCED_PARAMETER( operations )
	GZIPF_TEST_UNREFERENCED_PARAMETER( operations_size )

	return( (struct fuse *) private_data );
}

int fuse_mount(
     struct fuse *fuse_handle GZIPF_TEST_ATTRIBUTE_UNUSED,
     const char *mount_point GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( fuse_handle )
	GZIPF_TEST_UNREFERENCED_PARAMETER( mount_point )

	if( gzipf_test_tools_gzipfmount_failing_fuse_function == GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_MOUNT )
	{
		return( -1 );
	}
	return( 0 );
}

int fuse_daemonize(
     int foreground GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( foreground )

	if( gzipf_test_tools_gzipfmount_failing_fuse_function == GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_DAEMONIZE )
	{
		return( -1 );
	}
	return( 0 );
}

int fuse_loop(
     struct fuse *fuse_handle GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	gzipf_test_tools_gzipfmount_number_of_fuse_loops++;

	if( gzipf_test_tools_gzipfmount_failing_fuse_function == GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_LOOP )
	{
		return( -1 );
	}
	return( 0 );
}

void fuse_unmount(
      struct fuse *fuse_handle GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( fuse_handle )
}

void fuse_destroy(
      struct fuse *fuse_handle GZIPF_TEST_ATTRIBUTE_UNUSED )
{
	GZIPF_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	gzipf_test_tools_gzipfmount_number_of_fuse_destroys++;

	/* libfuse calls the destroy operation
	 */
	mount_fuse_destroy(
	 NULL );
}

/* The file descriptors of the original standard output and error output
 */
int gzipf_test_tools_gzipfmount_saved_stdout = -1;
int gzipf_test_tools_gzipfmount_saved_stderr = -1;

/* Redirects the standard output and error output of the program to a file
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfmount_redirect_output(
     void )
{
	int file_descriptor = 0;

	fflush(
	 stdout );
	fflush(
	 stderr );

	file_descriptor = open(
	                   GZIPF_TEST_TOOLS_GZIPFMOUNT_OUTPUT_FILENAME,
	                   O_WRONLY | O_CREAT | O_TRUNC,
	                   0600 );

	if( file_descriptor == -1 )
	{
		return( 0 );
	}
	/* The signal handler closes file descriptor 0, hence do not use it for the copies
	 */
	gzipf_test_tools_gzipfmount_saved_stdout = fcntl(
	                                           1,
	                                           F_DUPFD,
	                                           3 );

	gzipf_test_tools_gzipfmount_saved_stderr = fcntl(
	                                           2,
	                                           F_DUPFD,
	                                           3 );

	if( ( gzipf_test_tools_gzipfmount_saved_stdout == -1 )
	 || ( gzipf_test_tools_gzipfmount_saved_stderr == -1 ) )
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
void gzipf_test_tools_gzipfmount_restore_output(
      void )
{
	fflush(
	 stdout );
	fflush(
	 stderr );

	dup2(
	 gzipf_test_tools_gzipfmount_saved_stdout,
	 1 );
	dup2(
	 gzipf_test_tools_gzipfmount_saved_stderr,
	 2 );
	close(
	 gzipf_test_tools_gzipfmount_saved_stdout );
	close(
	 gzipf_test_tools_gzipfmount_saved_stderr );
}

/* Runs the main function of gzipfmount
 * Returns the exit status
 */
int gzipf_test_tools_gzipfmount_run(
     const char *argument1,
     const char *argument2,
     const char *argument3,
     const char *argument4 )
{
	const char *arguments[ 4 ];

	char *argv[ 6 ];

	int argc           = 0;
	int argument_index = 0;
	int result         = 0;

	arguments[ 0 ] = argument1;
	arguments[ 1 ] = argument2;
	arguments[ 2 ] = argument3;
	arguments[ 3 ] = argument4;

	argv[ argc++ ] = (char *) "gzipfmount";

	for( argument_index = 0;
	     argument_index < 4;
	     argument_index++ )
	{
		if( arguments[ argument_index ] != NULL )
		{
			argv[ argc++ ] = (char *) arguments[ argument_index ];
		}
	}
	argv[ argc ] = NULL;

	/* Restart parsing the command line options
	 */
	optind = 1;

	gzipfmount_mount_handle = NULL;

	if( gzipf_test_tools_gzipfmount_redirect_output() != 1 )
	{
		return( -1 );
	}
	result = gzipfmount_main(
	          argc,
	          argv );

	gzipf_test_tools_gzipfmount_restore_output();

	return( result );
}

/* Tests the gzipfmount main function
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfmount_main(
     void )
{
	int fuse_function = 0;
	int result        = 0;

	result = gzipf_test_tools_gzipfmount_run(
	          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
	          "mount_point",
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "gzipf_test_tools_gzipfmount_number_of_fuse_loops",
	 gzipf_test_tools_gzipfmount_number_of_fuse_loops,
	 1 );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "gzipf_test_tools_gzipfmount_number_of_fuse_destroys",
	 gzipf_test_tools_gzipfmount_number_of_fuse_destroys,
	 1 );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "gzipfmount_mount_handle",
	 gzipfmount_mount_handle );

	result = gzipf_test_tools_gzipfmount_run(
	          "-v",
	          "-Xallow_root",
	          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
	          "mount_point" );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = gzipf_test_tools_gzipfmount_run(
	          "-h",
	          NULL,
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = gzipf_test_tools_gzipfmount_run(
	          "-V",
	          NULL,
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = gzipf_test_tools_gzipfmount_run(
	          "-Z",
	          NULL,
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = gzipf_test_tools_gzipfmount_run(
	          NULL,
	          NULL,
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = gzipf_test_tools_gzipfmount_run(
	          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
	          NULL,
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	result = gzipf_test_tools_gzipfmount_run(
	          "gzipf_test_tools_gzipfmount_missing.tmp",
	          "mount_point",
	          NULL,
	          NULL );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	/* Test error cases where fuse_mount, fuse_daemonize and fuse_loop fail
	 */
	for( fuse_function = GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_MOUNT;
	     fuse_function <= GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_LOOP;
	     fuse_function++ )
	{
		gzipf_test_tools_gzipfmount_failing_fuse_function   = fuse_function;
		gzipf_test_tools_gzipfmount_number_of_fuse_destroys = 0;

		result = gzipf_test_tools_gzipfmount_run(
		          "-X",
		          "allow_root",
		          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
		          "mount_point" );

		gzipf_test_tools_gzipfmount_failing_fuse_function = GZIPF_TEST_TOOLS_GZIPFMOUNT_FUSE_FUNCTION_NONE;

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EXIT_FAILURE );

		GZIPF_TEST_ASSERT_EQUAL_INT(
		 "gzipf_test_tools_gzipfmount_number_of_fuse_destroys",
		 gzipf_test_tools_gzipfmount_number_of_fuse_destroys,
		 1 );

		GZIPF_TEST_ASSERT_IS_NULL(
		 "gzipfmount_mount_handle",
		 gzipfmount_mount_handle );
	}
	return( 1 );

on_error:
	return( 0 );
}

#if defined( GZIPF_TEST_FUNCTION_HOOKS )

/* Tests the gzipfmount main function with initialization functions failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfmount_main_initialization_failures(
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

		result = gzipf_test_tools_gzipfmount_run(
		          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
		          "mount_point",
		          NULL,
		          NULL );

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

/* Tests the gzipfmount main function with malloc failing
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfmount_main_malloc_failures(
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

		result = gzipf_test_tools_gzipfmount_run(
		          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
		          "mount_point",
		          NULL,
		          NULL );

		triggered = ( gzipf_test_malloc_attempts_before_fail == -1 );

		gzipf_test_malloc_attempts_before_fail = -1;

		GZIPF_TEST_ASSERT_IS_NULL(
		 "gzipfmount_mount_handle",
		 gzipfmount_mount_handle );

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

/* Tests the gzipfmount signal handler
 * Returns 1 if successful or 0 if not
 */
int gzipf_test_tools_gzipfmount_signal_handler(
     void )
{
	libcerror_error_t *error                = NULL;
	libgzipf_file_t *gzipf_file             = NULL;
	libgzipf_internal_file_t *internal_file = NULL;
	libgzipf_io_handle_t *io_handle         = NULL;
	int result                              = 0;

	/* Test without a mount handle, this closes stdin
	 */
	gzipfmount_mount_handle = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_gzipfmount_redirect_output(),
	 1 );

	gzipfmount_signal_handler(
	 0 );

	gzipf_test_tools_gzipfmount_restore_output();

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "gzipfmount_abort",
	 gzipfmount_abort,
	 1 );

	result = mount_handle_initialize(
	          &gzipfmount_mount_handle,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with stdin already closed
	 */
	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_gzipfmount_redirect_output(),
	 1 );

	gzipfmount_signal_handler(
	 0 );

	gzipf_test_tools_gzipfmount_restore_output();

	/* Reopen stdin, otherwise the file below would use its file descriptor
	 * and be closed by the signal handler
	 */
	if( freopen(
	     GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
	     "rb",
	     stdin ) == NULL )
	{
		goto on_error;
	}
	result = mount_handle_open(
	          gzipfmount_mount_handle,
	          GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test with a file that cannot be signalled to abort
	 */
	result = mount_file_system_get_file_by_index(
	          gzipfmount_mount_handle->file_system,
	          0,
	          &gzipf_file,
	          &error );

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_file            = (libgzipf_internal_file_t *) gzipf_file;
	io_handle                = internal_file->io_handle;
	internal_file->io_handle = NULL;

	GZIPF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 gzipf_test_tools_gzipfmount_redirect_output(),
	 1 );

	gzipfmount_signal_handler(
	 0 );

	gzipf_test_tools_gzipfmount_restore_output();

	result = mount_handle_signal_abort(
	          gzipfmount_mount_handle,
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

	mount_fuse_destroy(
	 NULL );

	GZIPF_TEST_ASSERT_IS_NULL(
	 "gzipfmount_mount_handle",
	 gzipfmount_mount_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( gzipfmount_mount_handle != NULL )
	{
		mount_fuse_destroy(
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_LIBFUSE3 ) && ( FUSE_MAJOR_VERSION == 3 ) && ( FUSE_MINOR_VERSION < 17 ) && defined( __GNUC__ ) && !defined( WINAPI ) && !defined( LIBGZIPF_DLL_IMPORT ) && !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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

#if defined( GZIPF_TEST_TOOLS_GZIPFMOUNT )

	if( gzipf_test_tools_gzipfmount_write_file(
	     GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME,
	     72 ) != 1 )
	{
		goto on_error;
	}
	GZIPF_TEST_RUN(
	 "gzipfmount main",
	 gzipf_test_tools_gzipfmount_main );

#if defined( GZIPF_TEST_FUNCTION_HOOKS )

	GZIPF_TEST_RUN(
	 "gzipfmount main initialization failures",
	 gzipf_test_tools_gzipfmount_main_initialization_failures );

#endif
#if defined( HAVE_GZIPF_TEST_MEMORY )

	GZIPF_TEST_RUN(
	 "gzipfmount main malloc failures",
	 gzipf_test_tools_gzipfmount_main_malloc_failures );

#endif
	GZIPF_TEST_RUN(
	 "gzipfmount_signal_handler",
	 gzipf_test_tools_gzipfmount_signal_handler );

	remove(
	 GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME );
	remove(
	 GZIPF_TEST_TOOLS_GZIPFMOUNT_OUTPUT_FILENAME );

#endif /* defined( GZIPF_TEST_TOOLS_GZIPFMOUNT ) */

	return( EXIT_SUCCESS );

#if defined( GZIPF_TEST_TOOLS_GZIPFMOUNT )

on_error:
	remove(
	 GZIPF_TEST_TOOLS_GZIPFMOUNT_FILENAME );
	remove(
	 GZIPF_TEST_TOOLS_GZIPFMOUNT_OUTPUT_FILENAME );

	return( EXIT_FAILURE );

#endif
}

