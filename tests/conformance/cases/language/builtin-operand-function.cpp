/* cf-test
purpose = "Indirection through a function pointer produces a callable function."
clauses = ["over.built"]
mode = "run"
result = 42
*/
int f() { return 42; }
using P = int (*)();
struct C {
  operator P() const { return f; }
};
int main() { return (*C{})(); }
