// Cross a CRT allocation boundary in both directions under /MD.
#define _CRT_NONSTDC_NO_DEPRECATE
#include <cstdlib>
#include <cstring>
#include <cwchar>

#ifdef PROVIDER
char *duplicate(const char *s) { return ::strdup(s); }
wchar_t *duplicate(const wchar_t *s) { return ::_wcsdup(s); }
int release(char *text, wchar_t *wide) {
  bool ok = text && wide && !std::strcmp(text, "ASCII") &&
            !std::wcscmp(wide, L"\u6D4B\u8BD5");
  std::free(text);
  std::free(wide);
  return ok ? 42 : 1;
}
#else
char *duplicate(const char *);
wchar_t *duplicate(const wchar_t *);
int release(char *, wchar_t *);
int main() {
  char input[] = "source";
  wchar_t value[] = L"\u4E2D\u6587";
  char *text = duplicate(input);
  wchar_t *wide = duplicate(value);
  input[0] = 'X';
  value[1] = L'Y';
  bool ok = text && wide && !std::strcmp(text, "source") &&
            !std::wcscmp(wide, L"\u4E2D\u6587");
  std::free(text);
  std::free(wide);
  return ok ? release(::_strdup("ASCII"), ::wcsdup(L"\u6D4B\u8BD5")) : 2;
}
#endif
