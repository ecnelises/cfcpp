/* cf-test
purpose = "Use an immutable field through a reference to a base with a mutable sibling."
clauses = ["expr.const"]
mode = "run"
result = 42
*/
struct B {
  mutable int n;
  int k;
};
struct D : B {
  int more;
};
constexpr D d{{10, 31}, 1};
constexpr const B &b = d;
static_assert(b.k == 31);
int main() {
  b.n += 1;
  return b.n + b.k;
}
