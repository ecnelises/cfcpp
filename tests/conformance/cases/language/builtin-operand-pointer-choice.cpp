/* cf-test
purpose = "Indirection excludes an arithmetic conversion."
clauses = ["over.built"]
mode = "run"
result = 42
*/
int n = 42;
struct C {
  operator int *() const { return &n; }
  operator int() const { return 0; }
};
int main() { return *C{}; }
