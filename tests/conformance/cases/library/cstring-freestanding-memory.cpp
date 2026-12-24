/* cf-test
purpose = "Resolve byte operations and both overlapping move directions without the target libc."
clauses = ["cstring.syn"]
mode = "run"
result = 42
*/
#include <cstring>
int main() {
  unsigned char x[16]{};
  if (std::memset(x, 0x1ff, 12) != x || x[12] || x[0] != 255)
    return 1;
  const unsigned char y[] = {1, 2, 3, 4, 5};
  auto copy = &std::memcpy;
  if (copy(x, y, 5) != x || std::memcmp(x, y, 5))
    return 2;
  if (std::memmove(x + 2, x, 5) != x + 2 || std::memcmp(x + 2, y, 5))
    return 3;
  if (std::memmove(x, x + 2, 5) != x || std::memcmp(x, y, 5))
    return 4;
  if (std::memmove(x, x, 16) != x || std::memcmp(x + 7, y, 5) <= 0)
    return 5;
  return x[7] == 255 && x[12] == 0 ? 42 : 6;
}
