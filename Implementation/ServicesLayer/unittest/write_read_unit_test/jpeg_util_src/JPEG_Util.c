//
// JPEG_IO_Aux.c - implementation of ReadJPEG and WriteJPEG functions.
//
// ReadJPEG reads in a jpeg, converts it to PPM format. It uses
// callbacks passed in by JPEG_IO.
//
// WriteJPEG converts a PPM into jpeg, then writes it out.
//
// These functions use the jpegsr6 C library for reading and writing JPEGs.
// They are based on the examples given in int jpegsr6 directory.

#include "JPEG_Util.h"
#include <stdio.h>		//must be included before jpeglib.h because of FILE type 
#include "jpeglib.h"
#include "jerror.h"
#include <setjmp.h>

//
// IMPORTANT:
// These structs are neccesary for the custom error callback. Though it is not
// neccesary for the reader to function, it would be nice to have feedback in
// the event of an error isntead of just 'exit()'ing the whole program, because
// that would be confusing during the test

typedef struct _tagmy_error_mgr{
  struct jpeg_error_mgr pub;	/* "public" fields */
  jmp_buf setjmp_buffer;		/* for return to caller */
}my_error_mgr;


METHODDEF(void)	my_error_exit (j_common_ptr cinfo)	//replacement for standard error handler
{
  my_error_mgr* myerr = (my_error_mgr*) cinfo->err;	//typecase error pointer to this custom type
  (*cinfo->err->output_message) (cinfo);			//display error message
  longjmp(myerr->setjmp_buffer, 1);					//no idea... apparently it returns control to the program
}	

int ReadJPEG (DIMSFUNC SetDimensions, ROWFUNC SetRow, const char* inputFileName)
{
	struct jpeg_decompress_struct cinfo;	//struct containing parameters for decompression and pointers to working space
	my_error_mgr jerr;				//error handler 
	JSAMPARRAY buffer;						//some crazy library-specific buffer stuff
	FILE* fin;								//input file
	int row_stride=0;						//size of a row read in
	int cur_row=0;							//current row being read in

	fin = fopen (inputFileName, "rb");				//open file for binary read
	if(!fin){
		/*char buf[100];
		sprintf(buf,"Error opening file: \"%s\"\n",inputFileName);
		string tstr = buf;
		Message::printMessage(3,"JPEG_Reader",tstr);*/
		//printf("JPEG_Reader: Error opening file: \"%s\"\n",inputFileName);
		return 0;
	}

	cinfo.err = jpeg_std_error(&jerr.pub);	//the decompress needs a struct ptr to store errors
	jerr.pub.error_exit = my_error_exit;	//custom error callback function
	if(setjmp(jerr.setjmp_buffer)){			//establish the setjmp return context for my_error_exit to use
		//printf("JPEG_Reader: Errors in error detection setup... somehow\n");
		/*Message::printMessage(3,"JPEG_Reader","Errors in error detection setup... somehow\n");*/
		jpeg_destroy_decompress(&cinfo);
		fclose(fin);
		return 0;
	}

	//intialize the decompressor
	jpeg_create_decompress(&cinfo);			//initialize decompression struct
	jpeg_stdio_src(&cinfo, fin);			//tell it that the data source is

	//passed TRUE to reject a tables-only JPEG file as an error. * See libjpeg.doc for more info.
	jpeg_read_header(&cinfo, TRUE);			//input the file parameters from the header of the jpeg
	
	//dont change cinfo to allow decompress to use the defaults in jpeg_read_header
	jpeg_start_decompress(&cinfo);			//begin decompression... simple enough

	//make sure its the right bpp and then set up the data of the ppm_image so the writing can begin
	if(cinfo.output_components != 3){
		//printf("JPEG_Reader: Invalid color component size: %d\n",cinfo.output_components);
		/*char buf[100];
		sprintf(buf,"Invalid color component size: %d\n",cinfo.output_components);
		string tstr = buf;
		Message::printMessage(3,"JPEG_Reader",tstr);*/
		jpeg_finish_decompress(&cinfo);
		jpeg_destroy_decompress(&cinfo);
		fclose(fin);
		return 0;
	}

	SetDimensions (cinfo.output_height, cinfo.output_width);				//callback with dimensions 

	
	//allocate the memory buffer to hold one scanline
	row_stride = cinfo.output_width * cinfo.output_components;		//find row size (total size of data in bytes)
	//alloc_sarray is a function pointer to a func that allocates memory inside the cinfo struct. this is used
	//because jpeg_destroy_decompress will free this data automatically.
	buffer = (*cinfo.mem->alloc_sarray)	((j_common_ptr) &cinfo, JPOOL_IMAGE, row_stride, 1);

	//read in each scanline
	while(cinfo.output_scanline < cinfo.output_height){		//.output_scanline is the current line being read.
		jpeg_read_scanlines(&cinfo, buffer, 1);				//read 1 scanline into the buffer.
															//* note .output_scanline is auto-incremented 
		SetRow (cur_row, (unsigned char*)buffer[0]);		//callback with a row of data
		cur_row++;
	}

	//clean it all up
	jpeg_finish_decompress(&cinfo);			//done with decompression. dont know what this does.
	jpeg_destroy_decompress(&cinfo);		//free up memory associated with cinfo
	fclose(fin);							//close the input file

	if(jerr.pub.num_warnings > 0){
		//printf("JPEG_Reader: %d warnings decoding image. ignoring...\n",jerr.pub.num_warnings);
		/*char buf[100];
		sprintf(buf,"%d warnings decoding image. ignoring...\n",jerr.pub.num_warnings);
		string tstr = buf;
		Message::printMessage(3,"JPEG_Reader",tstr);*/

		//WE HAVE SOME ERRORS. IGNORE THEM FOR NOW I GUESS
	}

	return 1;
}

int
WriteJPEG (GETROWFUNC GetRow, int image_height, int image_width, const char* outputFileName)
{
  struct jpeg_compress_struct cinfo;
  struct jpeg_error_mgr jerr;
  FILE * outfile;		/* target file */
  JSAMPROW row_pointer[1];	/* pointer to JSAMPLE row[s] */
  int row_stride;		/* physical row width in image buffer */
  int quality = 75; // default compression quality
  int cur_row = 0;

  /* Step 1: allocate and initialize JPEG compression object */

  /* We have to set up the error handler first, in case the initialization
   * step fails.  (Unlikely, but it could happen if you are out of memory.)
   * This routine fills in the contents of struct jerr, and returns jerr's
   * address which we place into the link field in cinfo.
   */
  cinfo.err = jpeg_std_error(&jerr);
  /* Now we can initialize the JPEG compression object. */
  jpeg_create_compress(&cinfo);

  /* Step 2: specify data destination (eg, a file) */
  /* Note: steps 2 and 3 can be done in either order. */

  /* Here we use the library-supplied code to send compressed data to a
   * stdio stream.  You can also write your own code to do something else.
   * VERY IMPORTANT: use "b" option to fopen() if you are on a machine that
   * requires it in order to write binary files.
   */

  if ((outfile = fopen(outputFileName, "wb")) == 0) {
	  //printf(stderr, "can't open %s\n", outputFileName);
	  return(0);
  }
  jpeg_stdio_dest(&cinfo, outfile);

  /* Step 3: set parameters for compression */

  /* First we supply a description of the input image.
   * Four fields of the cinfo struct must be filled in:
   */
  cinfo.image_width = image_width; 	/* image width and height, in pixels */
  cinfo.image_height = image_height;
  cinfo.input_components = 3;		/* # of color components per pixel */
  cinfo.in_color_space = JCS_RGB; 	/* colorspace of input image */
  /* Now use the library's routine to set default compression parameters.
   * (You must set at least cinfo.in_color_space before calling this,
   * since the defaults depend on the source color space.)
   */
  jpeg_set_defaults(&cinfo);
  /* Now you can set any non-default parameters you wish to.
   * Here we just illustrate the use of quality (quantization table) scaling:
   */
  jpeg_set_quality(&cinfo, quality, TRUE /* limit to baseline-JPEG values */);

  /* Step 4: Start compressor */

  /* TRUE ensures that we will write a complete interchange-JPEG file.
   * Pass TRUE unless you are very sure of what you're doing.
   */
  jpeg_start_compress(&cinfo, TRUE);

  /* Step 5: while (scan lines remain to be written) */
  /*           jpeg_write_scanlines(...); */

  /* Here we use the library's state variable cinfo.next_scanline as the
   * loop counter, so that we don't have to keep track ourselves.
   * To keep things simple, we pass one scanline per call; you can pass
   * more if you wish, though.
   */
  //row_stride = image_width * 3;	/* JSAMPLEs per row in image_buffer */

  while (cinfo.next_scanline < cinfo.image_height) {
    /* jpeg_write_scanlines expects an array of pointers to scanlines.
     * Here the array is only one element long, but you could pass
     * more than one scanline at a time if that's more convenient.
     */
	row_pointer[0] = GetRow (cur_row); // callback to get a row of data
	if (row_pointer[0] == 0) {
	  //printf(stderr, "no image data");
		return (0);
	}
	(void) jpeg_write_scanlines(&cinfo, row_pointer, 1);
	cur_row++;
  }

  /* Step 6: Finish compression */

  jpeg_finish_compress(&cinfo);
  /* After finish_compress, we can close the output file. */
  fclose(outfile);

  /* Step 7: release JPEG compression object */

  /* This is an important step since it will release a good deal of memory. */
  jpeg_destroy_compress(&cinfo);

  return 1;
}
