/* cf-test
purpose = "Require and use both transparent function objects for lookup."
clauses = ["unord.req"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_set>
struct K {
  int v;
};
struct H {
  using is_transparent = void;
  std::size_t operator()(int x) const { return x; }
  std::size_t operator()(K x) const { return x.v; }
};
struct E {
  using is_transparent = void;
  bool operator()(int x, int y) const { return x == y; }
  bool operator()(K x, int y) const { return x.v == y; }
  bool operator()(int x, K y) const { return x == y.v; }
};
int main() {
  std::unordered_set<int, H, E> s{42};
  return s.contains(K{42}) ? *s.find(K{42}) : 1;
}
