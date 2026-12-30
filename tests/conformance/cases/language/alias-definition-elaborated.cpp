/* cf-test
purpose = "Refer to an existing outer tag without declaring a nested class."
clauses = ["dcl.typedef", "dcl.type.elab"]
mode = "run"
result = 42
*/
struct B {
  int x;
};
struct C {
  using A = struct B;
};
int main() {
  B b{42};
  C::A a = b;
  return a.x;
}
