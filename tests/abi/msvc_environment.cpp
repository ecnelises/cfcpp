// Exchange UCRT environment copies between objects using /MD.
#define _CRT_SECURE_NO_WARNINGS
#include <cstdlib>
#include <cstring>
#include <cwchar>

#ifdef PROVIDER
bool same_args(int *n, char ***a, wchar_t ***w) {
  return n == &__argc && a == &__argv && w == &__wargv && n == __p___argc() &&
         a == __p___argv() && w == __p___wargv();
}
bool same_tables(char ***a, wchar_t ***b) {
  return a == &_environ && b == &_wenviron && a == __p__environ() &&
         b == __p__wenviron();
}
char *read_env(const char *key, std::size_t *count) {
  char *p = nullptr;
  return _dupenv_s(&p, count, key) ? nullptr : p;
}
wchar_t *read_env(const wchar_t *key, std::size_t *count) {
  wchar_t *p = nullptr;
  return _wdupenv_s(&p, count, key) ? nullptr : p;
}
int consume(char *a, wchar_t *b) {
  bool ok = a && b && strnlen(a, 20) == 4 && wcsnlen(b, 20) == 2 &&
            std::strcmp(a, "next") == 0 && std::wcscmp(b, L"\u65e5\u672c") == 0;
  std::free(a);
  std::free(b);
  return ok ? 42 : 1;
}
#else
bool same_args(int *, char ***, wchar_t ***);
bool same_tables(char ***, wchar_t ***);
char *read_env(const char *, std::size_t *);
wchar_t *read_env(const wchar_t *, std::size_t *);
int consume(char *, wchar_t *);
int main(int argc, char **argv) {
  if (!same_args(&__argc, &__argv, &__wargv) || __argc != argc ||
      __argv != argv || __argv[argc])
    return 9;
  const char *key = "CFCPP_TEST_NARROW";
  const wchar_t *wide = L"CFCPP_TEST_WIDE";
  if (_putenv_s(key, "first") || _wputenv_s(wide, L"\u4e2d\u6587"))
    return 2;
  if (!same_tables(&_environ, &_wenviron))
    return 7;
  std::size_t n = 0, m = 0;
  char *a = read_env(key, &n);
  wchar_t *b = read_env(wide, &m);
  if (!a || !b || n != 6 || m != 3)
    return 3;
  if (_putenv("CFCPP_TEST_NARROW=next") ||
      _wputenv(L"CFCPP_TEST_WIDE=\u65e5\u672c"))
    return 4;
  bool ok = !std::strcmp(a, "first") && !std::wcscmp(b, L"\u4e2d\u6587");
  std::free(a);
  std::free(b);
  if (!ok || _dupenv_s(&a, nullptr, key) || _wdupenv_s(&b, nullptr, wide))
    return 5;
  if (_putenv_s(key, "") || _wputenv_s(wide, L"") ||
      read_env(key, &n) || read_env(wide, &m) || n || m)
    return 6;
  if (!same_tables(__p__environ(), __p__wenviron()))
    return 8;
  return consume(a, b);
}
#endif
