/* cf-test
purpose = "Introduce a hidden friend class into ordinary lookup with an elaborated type."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
struct A {
  friend class H;
};
class H *p;
H *q;
int main() { return p == q ? 42 : 1; }
