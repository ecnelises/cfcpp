/* cf-test
purpose = "Indirection excludes a conversion to void pointer."
clauses = ["over.built"]
mode = "run"
result = 42
*/
int n = 42;
struct C {
  operator int *() const { return &n; }
  operator void *() const { return nullptr; }
};
int main() { return *C{}; }
