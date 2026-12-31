/* cf-test
purpose = "Retain access to an outer namespace alias."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
using I = int;
struct A {
  operator int();
};
class B {
  friend A::operator I();
};
int main() { return 42; }
