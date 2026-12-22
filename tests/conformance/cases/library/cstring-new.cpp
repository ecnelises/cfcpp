/* cf-test
purpose = "C23 string operations stop at the sentinel, explicitly wipe bytes and return separately allocated duplicates"
clauses = ["cstring.syn"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <cstring>
int main() {
  char a[8]{};
  if (std::memccpy(a, "xyz", 'y', 4) != a + 2 || a[2])
    return 1;
  if (std::memset_explicit(a, 0xf0, 6) != a ||
      static_cast<unsigned char>(a[5]) != 240)
    return 2;
  char *p = std::strndup("test", 2);
  char *q = std::strdup("q");
  int r = std::strcmp(p, "te") || std::strcmp(q, "q");
  std::free(p);
  std::free(q);
  return r ? 3 : 42;
}
