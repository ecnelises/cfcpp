/* cf-test
purpose = "A declared reference member keeps its declared type."
clauses = ["dcl.type.decltype"]
mode = "run"
result = 42
*/
struct A {
  int &n;
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  int a = 41;
  X r{a};
  ++a;
  return r.x;
}
