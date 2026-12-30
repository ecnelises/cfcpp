/* cf-test
purpose = "Read an ordinary field through a base pointer that also covers mutable data."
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
constexpr const B *p = &d;
static_assert(p->k == 31);
int main() { return p->n + p->k + d.more; }
