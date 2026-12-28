/* cf-test
purpose = "A base reference identifies its enclosing member during constant initialization of a containing class."
clauses = ["expr.const", "expr.static.cast", "class.base.init"]
mode = "run"
result = 42
*/
struct Root {
  int n = 12;
};
struct Leaf : Root {
  int m = 30;
};
constexpr int read(const Root &r) {
  return r.n + static_cast<const Leaf &>(r).m;
}
struct Wrap {
  int pad = 3;
  Leaf member;
  int q = read(member);
};
constexpr Wrap w{};
static_assert(w.q == 42);
int main() { return w.q; }
