/* cf-test
purpose = "Distinguish an aliased return type from a constructor name."
clauses = ["class.qual", "dcl.fct"]
mode = "run"
result = 42
*/
struct A {
  using Z = int;
};
using X = A;
X::Z(g)(int i) { return i; }
int main() { return g(42); }
