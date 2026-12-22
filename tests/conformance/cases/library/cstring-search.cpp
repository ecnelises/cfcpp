/* cf-test
purpose = "String and byte search overloads preserve the input qualification and find the terminating null"
clauses = ["cstring.syn","over.ics.rank"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  char a[] = "abcbca";
  const char *s = a;
  if (std::strchr(s, 'b') != s + 1 || std::strrchr(a, 'b') != a + 3 ||
      std::strchr(a, 0) != a + 6)
    return 1;
  if (std::strstr(s, "cbc") != s + 2 || std::strpbrk(a, "yc") != a + 2)
    return 2;
  if (std::strspn(a, "ab") != 2 || std::strcspn(s, "xc") != 2)
    return 3;
  return std::memchr(a, 'c', 3) == a + 2 ? 42 : 0;
}
