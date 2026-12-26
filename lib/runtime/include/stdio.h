#pragma once
#include <cstdio>
using std::size_t;
using std::FILE;
#if (defined(__linux__) || defined(__APPLE__)) &&                              \
    (defined(_GNU_SOURCE) || defined(_DEFAULT_SOURCE) ||                       \
     defined(_DARWIN_C_SOURCE) ||                                              \
     (defined(_POSIX_C_SOURCE) && _POSIX_C_SOURCE >= 200809L))
extern "C" FILE *popen(const char *, const char *);
extern "C" int pclose(FILE *);
#endif
using std::va_list;
using std::fpos_t;
using std::vprintf;
using std::vfprintf;
using std::vsprintf;
using std::vsnprintf;
using std::vscanf;
using std::vfscanf;
using std::vsscanf;
using std::tmpnam;
using std::fgetpos;
using std::fsetpos;
using std::puts;
using std::putchar;
using std::getchar;
using std::printf;
using std::fprintf;
using std::sprintf;
using std::snprintf;
using std::scanf;
using std::fscanf;
using std::sscanf;
using std::fopen;
using std::freopen;
using std::tmpfile;
using std::fclose;
using std::fflush;
using std::fgetc;
using std::getc;
using std::ungetc;
using std::fputc;
using std::putc;
using std::fputs;
using std::fgets;
using std::feof;
using std::ferror;
using std::clearerr;
using std::fread;
using std::fwrite;
using std::fseek;
using std::ftell;
using std::rewind;
using std::perror;
using std::remove;
using std::rename;
using std::setbuf;
using std::setvbuf;
