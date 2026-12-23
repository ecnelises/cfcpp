/* cf-test
purpose = "Prefer the member function over an enclosing type alias."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
using foo = int;
struct S {
  int foo() { return 42; }
  int f() { return foo(); }
};
int main() { return S{}.f(); }
