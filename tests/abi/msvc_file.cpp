#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <cstdio>
#include <stdio.h>
#include <type_traits>

static_assert(std::is_same_v<std::FILE, ::FILE>);
static_assert(std::is_same_v<std::FILE, ::_iobuf>);
static_assert(sizeof(FILE) == sizeof(void *) && alignof(FILE) == alignof(void *));

std::FILE *write_value(FILE *stream, int value);
int read_value(std::FILE *stream);

#ifdef PROVIDER
std::FILE *write_value(FILE *stream, int value) {
  return std::fputc(value, stream) == value ? stream : nullptr;
}
int read_value(std::FILE *stream) { return std::fgetc(stream); }
#else
int main() {
  auto f = std::fopen("mixed-stream.bin", "w+b");
  if (!f)
    return 1;
  bool ok = write_value(f, 42) == f && !std::fseek(f, 0, SEEK_SET) &&
            read_value(f) == 42 && std::fgetc(f) == EOF;
  return !std::fclose(f) && !std::remove("mixed-stream.bin") && ok ? 42 : 2;
}
#endif
