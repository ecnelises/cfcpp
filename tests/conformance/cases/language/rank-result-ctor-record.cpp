/* cf-test
purpose = "Use the prvalue result of construction from an unrelated class lvalue"
clauses = ["over.ics.rank","over.ics.user"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct X {
  int n;
  X(const A &a) : n(a.n) {}
};
int f(X &&x) { return x.n; }
int f(const X &) = delete;
int main() {
  A a{42};
  return f(a);
}
