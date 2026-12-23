/* cf-test
purpose = "The byte view carries the byte extent and respects the original element qualifiers."
clauses = ["span.objectrep"]
mode = "run"
result = 42
hosted = false
*/
#include <span>
template <class S>
concept Writable = requires(S s) { std::as_writable_bytes(s); };
static_assert(Writable<std::span<int>> && !Writable<std::span<const int>>);
int main() {
  int a[2]{40, 2};
  std::span s(a);
  auto bytes = std::as_bytes(s);
  static_assert(
      std::is_same_v<decltype(bytes), std::span<const std::byte, sizeof(a)>>);
  return bytes.size() == s.size_bytes() ? 42 : 0;
}
