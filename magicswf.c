#include "magicswf.h"
#include "format.h"
#include "exitcode.h"

void show_intro();
void show_error(const char *message);
void check_name(const char *name,const char *message,const int code);
FILE *open_input_file(const char *name);
FILE *create_output_file(const char *name);
void close_output_file(FILE *output);
void read_data(void *data,const size_t length,FILE *input);
void write_data(const void *data,const size_t length,FILE *output);
char *get_memory(const size_t length);
void check_executable(FILE *input);
void check_signature(FILE *input);
unsigned long int get_file_size(FILE *target);
void fast_data_dump(FILE *input,FILE *output,const size_t length);
void data_dump(FILE *input,FILE *output,const size_t length);
size_t get_name_without_extension_length(const char *source);
char *get_name_without_extension(const char *name);
char *get_name(const char *name,const char *extension);
unsigned long int copy_file(FILE *input,FILE *output);
void write_service_information(FILE *output,const unsigned long int length);
void compile_flash(const char *player,const char *flash,const char *result);
void work(const char *player,const char *flash);

int main(int argc, char *argv[])
{
 show_intro();
 switch (argc)
 {
  case 1:
  puts("You must give the Flash Player Projector file name and the Flash movie file name as the command-line arguments!");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
  case 2:
  puts("You don't give the Flash movie file name");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
  case 3:
  puts("Working... Please wait");
  work(argv[1],argv[2]);
  puts("The work has been finished");
  break;
  default:
  puts("You gave too many command-line arguments");
  exit(COMMAND_LINE_ARGUMENTS_ERROR);
  break;
 }
 return 0;
}

void show_intro()
{
 putchar('\n');
 puts("Magic swf 1.7.4");
 puts("A simple tool for converting an Adobe Flash movie to a standalone movie");
 puts("This software was made by Popov Evgeniy Alekseyevich,2011-2026 years");
 puts("This software is distributed under the GNU GENERAL PUBLIC LICENSE (version 2 or later) terms");
 putchar('\n');
}

void show_error(const char *message)
{
 fputc('\n',stderr);
 fputs(message,stderr);
 fputc('\n',stderr);
}

void check_name(const char *name,const char *message,const int code)
{
 size_t length=0;
 if (name!=NULL)
 {
  length=strlen(name);
 }
 if (length==0)
 {
  show_error(message);
  exit(code);
 }

}

FILE *open_input_file(const char *name)
{
 FILE *target=NULL;
 check_name(name,"The input file name is empty",EMPTY_SOURCE_NAME_ERROR);
 target=fopen(name,"rb");
 if (target==NULL)
 {
  show_error("Can't open the input file");
  exit(OPEN_FILE_ERROR);
 }
 return target;
}

FILE *create_output_file(const char *name)
{
 FILE *target=NULL;
 check_name(name,"The output file name is empty",EMPTY_TARGET_NAME_ERROR);
 target=fopen(name,"wb");
 if (target==NULL)
 {
  show_error("Can't create the output file");
  exit(CREATE_FILE_ERROR);
 }
 return target;
}

void close_output_file(FILE *output)
{
 if (fclose(output)!=0)
 {
  show_error("Can't close the output file correctly");
  exit(CLOSE_FILE_ERROR);
 }

}

void read_data(void *data,const size_t length,FILE *input)
{
 if (fread(data,sizeof(char),length,input)<length)
 {
  show_error("Can't read data!");
  exit(READ_DATA_ERROR);
 }

}

void write_data(const void *data,const size_t length,FILE *output)
{
 if (fwrite(data,sizeof(char),length,output)<length)
 {
  show_error("Can't write data!");
  exit(WRITE_DATA_ERROR);
 }

}

char *get_memory(const size_t length)
{
 char *memory=NULL;
 memory=(char*)calloc(length,sizeof(char));
 if(memory==NULL)
 {
  show_error("Can't allocate memory");
  exit(MEMORY_ALLOCATION_ERROR);
 }
 return memory;
}

void check_executable(FILE *input)
{
 char signature[2];
 read_data(signature,2,input);
 if (strncmp(signature,"MZ",2)!=0)
 {
  show_error("The executable file of the Flash Player projector was corrupted");
  exit(INVALID_FLASH_PROJECTOR_ERROR);
 }

}

void check_signature(FILE *input)
{
 char signature[3];
 read_data(signature,3,input);
 if (strncmp(signature,"FWS",3)!=0)
 {
  if (strncmp(signature,"CWS",3)!=0)
  {
   show_error("The Flash movie was corrupted");
   exit(INVALID_FLASH_MOVIE_ERROR);
  }

 }

}

unsigned long int get_file_size(FILE *target)
{
 long long int length=-1;
 if (file_seek(target,0,SEEK_END)!=0)
 {
  show_error("Can't get the file size!");
  exit(GET_FILE_SIZE_ERROR);
 }
 length=file_tell(target);
 if (length==-1)
 {
  show_error("Can't get the file size!");
  exit(GET_FILE_SIZE_ERROR);
 }
 if (file_seek(target,0,SEEK_SET)!=0)
 {
  show_error("Can't rewind the file!");
  exit(REWIND_FILE_ERROR);
 }
 if (length>INT_MAX)
 {
  show_error("The file is too big");
  exit(BIG_FILE_ERROR);
 }
 return length;
}

void data_dump(FILE *input,FILE *output,const size_t length)
{
 char *buffer=NULL;
 size_t current=0;
 size_t elapsed=0;
 size_t block=4096;
 buffer=get_memory(block);
 for (current=0;current<length;current+=block)
 {
  elapsed=length-current;
  if (elapsed<block)
  {
   block=elapsed;
  }
  read_data(buffer,block,input);
  write_data(buffer,block,output);
 }
 free(buffer);
}

void fast_data_dump(FILE *input,FILE *output,const size_t length)
{
 char *buffer=NULL;
 buffer=(char*)malloc(length);
 if (buffer==NULL)
 {
  data_dump(input,output,length);
 }
 else
 {
  read_data(buffer,length,input);
  write_data(buffer,length,output);
  free(buffer);
 }

}

size_t get_name_without_extension_length(const char *source)
{
 size_t index=0;
 size_t position=0;
 size_t length=0;
 if (source!=NULL)
 {
  length=strlen(source);
 }
 for (index=length;index>0;--index)
 {
  position=index-1;
  if ((source[position]==DIRECTORY_SEPARATOR)||(source[position]==UNIX_DIRECTORY_SEPARATOR))
  {
   break;
  }
  if (source[position]=='.')
  {
   if (position>0)
   {
    if ((source[position-1]!=DIRECTORY_SEPARATOR) && (source[position-1]!='.'))
    {
     if (source[position-1]!=UNIX_DIRECTORY_SEPARATOR)
     {
      length=position;
      break;
     }

    }

   }

  }

 }
 return length;
}

char *get_name_without_extension(const char *name)
{
 char *result=NULL;
 size_t length=0;
 length=get_name_without_extension_length(name);
 if (length>0)
 {
  result=get_memory(length+1);
  strncpy(result,name,length);
 }
 return result;
}

char *get_name(const char *name,const char *extension)
{
  char *result=NULL;
  char *name_without_extension=NULL;
  size_t name_length=0;
  size_t extension_length=0;
  name_without_extension=get_name_without_extension(name);
  if (name_without_extension!=NULL)
  {
   name_length=strlen(name_without_extension);
  }
  if (extension!=NULL)
  {
   extension_length=strlen(extension);
  }
  if ((name_length>0) && (extension_length>0))
  {
   result=get_memory(name_length+extension_length+1);
   strncpy(result,name_without_extension,name_length);
   strncat(result,extension,extension_length);
  }
  free(name_without_extension);
  return result;
}

unsigned long int copy_file(FILE *input,FILE *output)
{
 unsigned long int length=0;
 length=get_file_size(input);
 fast_data_dump(input,output,(size_t)length);
 return length;
}

void write_service_information(FILE *output,const unsigned long int length)
{
 service_information information;
 information.signature[0]='V';
 information.signature[1]='4';
 information.marker[0]=18;
 information.marker[1]=250;
 information.length=length;
 write_data(&information,sizeof(service_information),output);
}

void compile_flash(const char *player,const char *flash,const char *result)
{
 unsigned long int length=0;
 FILE *projector=NULL;
 FILE *swf=NULL;
 FILE *output=NULL;
 projector=open_input_file(player);
 swf=open_input_file(flash);
 check_executable(projector);
 check_signature(swf);
 output=create_output_file(result);
 copy_file(projector,output);
 length=copy_file(swf,output);
 write_service_information(output,length);
 fclose(projector);
 fclose(swf);
 close_output_file(output);
}

void work(const char *player,const char *flash)
{
 char *output=NULL;
 output=get_name(flash,".exe");
 compile_flash(player,flash,output);
 free(output);
}