/* cf-test
purpose = "Introduce an unqualified elaborated type in the nearest namespace."
clauses = ["dcl.typedef", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct C {
  using A = struct B;
};
struct B {
  int x;
};
int main() {
  C::A a{42};
  return a.x;
}
