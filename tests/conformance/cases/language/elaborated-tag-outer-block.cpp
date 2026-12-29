/* cf-test
purpose = "Find a visible incomplete class in an outer block."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
int main() {
  struct A;
  {
    struct B {
      struct A *p;
    };
    B b{};
    A *p = b.p;
    if (p)
      return 0;
  }
  return 42;
}
