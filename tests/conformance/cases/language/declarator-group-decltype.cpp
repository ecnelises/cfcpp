/* cf-test
purpose = "Parse a nested decltype conversion whose operand contains braces."
clauses = ["dcl.ambig.res"]
mode = "run"
result = 42
*/
struct A {
  int n;
};
struct B {
  A a;
};
struct C {
  B b;
};
int main() {
  C obj(B(decltype(A{}){42}));
  return obj.b.a.n;
}
