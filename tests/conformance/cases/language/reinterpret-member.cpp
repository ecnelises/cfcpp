/* cf-test
purpose = "Round-trip pointers to data and function members and reference a free function."
clauses = ["expr.reinterpret.cast"]
mode = "run"
result = 42
*/
struct A {
  int v;
  int add(int b) { return v + b; }
};
struct B {
  long v;
  double add() const;
};
int f(int n) { return n; }
int main() {
  A a{40};
  auto p = reinterpret_cast<long B::*>(&A::v);
  auto q = reinterpret_cast<int A::*>(p);
  auto u = reinterpret_cast<double (B::*)() const>(&A::add);
  auto v = reinterpret_cast<int (A::*)(int)>(u);
  if ((a.*v)(2) != 42)
    return 2;
  auto &g = reinterpret_cast<int (&)(int)>(f);
  return g(a.*q) + 2;
}
