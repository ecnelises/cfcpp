/* cf-test
purpose = "Memmove preserves the original source bytes on both forward and backward overlapping moves"
clauses = ["cstring.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <cstring>
int main() {
  char data[] = "abcdef";
  if (std::memmove(data + 1, data, 5) != data + 1 ||
      std::strcmp(data, "aabcde"))
    return 1;
  if (std::memmove(data, data + 1, 5) != data || std::strcmp(data, "abcdee"))
    return 2;
  char other[2] = {char(0xff), 0};
  return std::memcmp(other, data, 1) > 0 && std::strcmp(other, data) > 0 ? 42
                                                                         : 0;
}
