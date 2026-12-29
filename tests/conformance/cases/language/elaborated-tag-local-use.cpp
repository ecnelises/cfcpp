/* cf-test
purpose = "Refer to an incomplete class after the local class definition."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct A {
    struct S *p;
  };
  S *p = nullptr;
  A a{p};
  return a.p ? 0 : 42;
}
