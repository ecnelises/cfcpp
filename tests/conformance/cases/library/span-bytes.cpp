/* cf-test
purpose = "Writable bytes mutate an unsigned char array and as_bytes observes its representation."
clauses = ["span.objectrep","support.types.byteops"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
int main() {
  unsigned char a[3]{1, 2, 3};
  std::span x(a);
  auto p = std::as_writable_bytes(x);
  static_assert(decltype(p)::extent == 3);
  p[1] = std::byte{39};
  auto q = std::as_bytes(x);
  return std::to_integer<int>(q[1]) + a[2];
}
