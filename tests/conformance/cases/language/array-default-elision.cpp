/* cf-test
purpose = "Initialize elements from same-type prvalues with no viable copy constructor."
clauses = ["dcl.init.aggr","class.mem"]
mode = "run"
result = 42
*/
struct X {
  int n;
  explicit constexpr X(int v) : n(v) {}
  X(const X &) = delete;
};
struct S {
  X a[2]{X(40), X(2)};
};
constexpr S s{};
static_assert(s.a[0].n == 40);
int main() {
  S w{};
  return w.a[0].n + w.a[1].n;
}
