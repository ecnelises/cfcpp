#if !__has_builtin(__builtin_strlen) || !__has_builtin(__builtin_wcslen) ||    \
    !__has_builtin(__builtin_u8strlen) || !__has_builtin(__builtin_strchr) ||  \
    !__has_builtin(__builtin_wcschr) || !__has_builtin(__builtin_memchr) ||    \
    !__has_builtin(__builtin_char_memchr) ||                                   \
    !__has_builtin(__builtin_wmemchr) || !__has_builtin(__builtin_u8memchr) || \
    !__has_builtin(__builtin_memcmp) || !__has_builtin(__builtin_bcmp) ||      \
    !__has_builtin(__builtin_wmemcmp) || !__has_builtin(__builtin_strcmp) ||   \
    !__has_builtin(__builtin_strncmp) || !__has_builtin(__builtin_wcscmp) ||   \
    !__has_builtin(__builtin_wcsncmp)
#error Missing string builtin
#endif

using Size = decltype(sizeof 0);
constexpr char bytes[] = {'A', 0, '!', char(0xff), 0};
constexpr wchar_t wide[] = {L'X', 0, L'!', wchar_t(-1), 0};
constexpr char8_t utf[] = u8"A\u03c0";
static_assert(__is_same(decltype(__builtin_strlen(bytes)), Size));
static_assert(__is_same(decltype(__builtin_memchr(bytes, 0, 0)), void *));
static_assert(__is_same(decltype(__builtin_strchr(bytes, 0)), char *));
static_assert(__is_same(decltype(__builtin_wmemchr(wide, 0, 0)), wchar_t *));
static_assert(__is_same(decltype(__builtin_u8memchr(utf, 0, 0)), char8_t *));
static_assert(__builtin_strlen(bytes) == 1 && __builtin_strlen(bytes + 1) == 0);
static_assert(__builtin_wcslen(wide + 2) == 2 && __builtin_u8strlen(utf) == 3);
static_assert(__builtin_strchr(bytes, 0) == bytes + 1 &&
              !__builtin_strchr(bytes, '!'));
static_assert(__builtin_wcschr(wide, 0) == wide + 1 &&
              !__builtin_wcschr(wide, L'!'));
static_assert(__builtin_char_memchr(bytes, 0x1ff, 4) == bytes + 3);
static_assert(__builtin_memchr(bytes, '!', 3) == bytes + 2);
static_assert(__builtin_wmemchr(wide, L'!', 3) == wide + 2);
static_assert(__builtin_u8memchr(utf, utf[2], 3) == utf + 2);
static_assert(!__builtin_memchr(bytes, '!', 2) &&
              !__builtin_wmemchr(wide, L'!', 2));
static_assert(__builtin_strcmp(bytes, "A") == 0 &&
              __builtin_strcmp(bytes + 3, "x") > 0);
static_assert(__builtin_strncmp("a", "ab", 1) == 0 &&
              __builtin_strncmp("a", "ab", 2) < 0);
static_assert(__builtin_memcmp(bytes, "A\0?", 2) == 0 &&
              __builtin_memcmp(bytes, "A\0?", 3) < 0);
static_assert(__builtin_bcmp(bytes, "A\0?", 3) != 0 &&
              !__builtin_bcmp(bytes, "A\0?", 2));
static_assert(__builtin_wcscmp(wide, L"X") == 0 &&
              __builtin_wcsncmp(L"a", L"b", 1) < 0);
static_assert(__builtin_wcsncmp(wide, L"X\0?", 3) == 0 &&
              __builtin_wmemcmp(wide, L"X\0?", 3) < 0);
static_assert((__builtin_wmemcmp(wide + 3, L" ", 1) < 0) == (wchar_t(-1) < 0));
constexpr char limited[] = {'a', 'b'};
static_assert(__builtin_strncmp(limited, "abc", 2) == 0);
static_assert(!__builtin_memcmp(nullptr, nullptr, 0) &&
              !__builtin_memchr(nullptr, 0, 0));
static_assert(__builtin_strncmp(bytes, "A", 1024) == 0);

constexpr bool local() {
  char a[] = "abcd";
  auto p = __builtin_strchr(a, 'c');
  *p = 0;
  return __builtin_strlen(a) == 2 && __builtin_memcmp(a, "ab\0d", 5) == 0;
}
static_assert(local());
int main() {
  char a[] = "abc";
  int x = 0, y = 0, z = 2;
  auto p = __builtin_memchr(a + x++, 'b' + y++, z++);
  return p == a + 1 && x == 1 && y == 1 && z == 3 && local() &&
                 __builtin_wcslen(wide + 2) == 2 &&
                 __builtin_strcmp(a, "abb") > 0 &&
                 __builtin_u8memchr(utf, utf[1], 2) == utf + 1
             ? 42
             : 1;
}
