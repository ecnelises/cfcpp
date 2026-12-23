/* cf-test
purpose = "Check stream, buffering, file position and edition-dependent macros."
clauses = ["cstdio.syn","c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cstdio>
static_assert(EOF < 0 && BUFSIZ > 0 && FILENAME_MAX > 0 && L_tmpnam > 0);
static_assert(FOPEN_MAX >= 8 && TMP_MAX >= 25);
static_assert(SEEK_SET != SEEK_CUR && SEEK_CUR != SEEK_END &&
              SEEK_END != SEEK_SET);
static_assert(_IOFBF != _IOLBF && _IOLBF != _IONBF && _IONBF != _IOFBF);
#if __cplusplus >= 202603L
static_assert(__STDC_VERSION_STDIO_H__ == 202311L && _PRINTF_NAN_LEN_MAX >= 3);
#endif
int main() {
  std::FILE *f = NULL;
  return f ? 1 : 42;
}
