/* cf-test
purpose = "A potentially throwing default argument changes the exception specification of the enclosing implicit copy."
clauses = ["class.copy.ctor", "except.spec", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
int f() { return 42; }
struct Leaf {
  int n;
  Leaf() : n(0) {}
  Leaf(const Leaf&, int x = f()) noexcept : n(x) {}
};
struct Tree { Leaf leaf; };
int main() {
  Tree a{};
  static_assert(!noexcept(Leaf(a.leaf)));
  static_assert(noexcept(Leaf(a.leaf, 1)));
  static_assert(!noexcept(Tree(a)));
  Tree b(a);
  return b.leaf.n;
}
