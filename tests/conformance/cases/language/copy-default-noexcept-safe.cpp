/* cf-test
purpose = "A non-throwing default preserves the non-throwing implicit copy exception specification."
clauses = ["class.copy.ctor", "except.spec", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
int f() noexcept { return 42; }
struct Leaf {
  int n;
  Leaf() : n(0) {}
  Leaf(const Leaf&, int x = f()) noexcept : n(x) {}
};
struct Tree { Leaf leaf; };
int main() {
  Tree a{};
  static_assert(noexcept(Leaf(a.leaf)));
  static_assert(noexcept(Tree(a)));
  Tree b(a);
  return b.leaf.n;
}
