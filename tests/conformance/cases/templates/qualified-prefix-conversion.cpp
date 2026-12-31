/* cf-test
purpose = "Distinguish a braced functional conversion from a declaration after a template-id."
clauses = ["temp.names", "expr.type.conv"]
mode = "run"
result = 42
*/
struct S {
  template<class U> struct A {
    int x = 42;
  };
};
int main() { return S::template A<int>{}.x; }
