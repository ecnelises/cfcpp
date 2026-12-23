/* cf-test
purpose = "A using-declaration selects one field of two distinct bases."
clauses = ["class.member.lookup", "basic.lookup.unqual", "namespace.udecl"]
mode = "run"
result = 42
*/
struct B {
  int n = 1;
};
struct C {
  int n = 42;
};
struct D : B, C {
  using C::n;
  int f() { return n; }
};
int main() {
  D d;
  return d.f();
}
