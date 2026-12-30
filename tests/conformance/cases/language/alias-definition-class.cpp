/* cf-test
purpose = "Construct a named class defined by the alias."
clauses = ["dcl.typedef"]
mode = "run"
result = 42
*/
using A = class B {
  int x;

public:
  B(int i) : x(i) {}
  int get() { return x; }
};
int main() { return A(42).get(); }
