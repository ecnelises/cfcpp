/* cf-test
purpose = "Find the enclosing namespace from a nested class definition."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
template<class T> struct A {
  struct B {
    struct S *p;
  };
};
S *q;
int main() { return q ? 0 : 42; }
