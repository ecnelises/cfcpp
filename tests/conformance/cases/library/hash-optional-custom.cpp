/* cf-test
purpose = "An empty optional never evaluates the contained type hash"
clauses = ["optional.hash"]
mode = "run"
result = 42
hosted = true
*/
#include <functional>
#include <optional>
struct Key {
  int n;
};
template <> struct std::hash<Key> {
  std::size_t operator()(const Key &x) const { throw x.n; }
};
int main() {
  std::optional<Key> key;
  auto h = std::hash<decltype(key)>{};
  auto first = h(key);
  if (h(key) != first)
    return 1;
  key = Key{42};
  try {
    h(key);
  } catch (int n) {
    return n;
  }
  return 2;
}
