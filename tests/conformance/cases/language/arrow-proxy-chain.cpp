/* cf-test
purpose = "Reapply member access through two distinct proxy classes"
clauses = ["over.ref","expr.ref"]
mode = "run"
result = 42
hosted = false
*/
struct A {
  int n;
};
struct P {
  A *p;
  constexpr A *operator->() const { return p; }
};
struct Q {
  P p;
  constexpr P operator->() const { return p; }
};
constexpr int f() {
  A a{40};
  Q q{{&a}};
  q->n += 2;
  return a.n;
}
static_assert(f() == 42);
int main() { return f(); }
