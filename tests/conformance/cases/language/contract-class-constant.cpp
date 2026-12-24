/* cf-test
purpose = "Access a non-trivial result at its destination during constant evaluation."
clauses = ["expr.const", "dcl.contract.res", "class.temporary"]
mode = "run"
result = 42
years = [26]
*/
struct T {
  int n;
  constexpr T(int n) : n(n) {}
  T(const T &) = delete;
  constexpr ~T() {}
};
constexpr T make() post(x : x.n == 42) { return T(42); }
static_assert(make().n == 42);
int main() { return make().n; }
