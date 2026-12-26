/* cf-test
purpose = "Keep memcpy and memmove addresses distinct and consistent across translation units."
clauses = ["cstring.syn", "dcl.inline", "expr.eq"]
mode = "run"
result = 42
hosted = true
units = ["units/memory-functions.cc"]
*/
#include <cstring>

using Transfer = void *(*)(void *, const void *, std::size_t) noexcept;
Transfer other_copy();
Transfer other_move();

int main() {
  auto copy = other_copy();
  auto move = other_move();
  if (copy != &std::memcpy || move != &std::memmove || copy == move)
    return 1;
  int src[] = {2, 40}, dst[3]{};
  if (copy(dst, src, sizeof(src)) != dst ||
      move(dst + 1, dst, sizeof(src)) != dst + 1)
    return 2;
  return dst[1] + dst[2];
}
