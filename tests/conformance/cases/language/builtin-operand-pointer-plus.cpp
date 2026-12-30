/* cf-test
purpose = "Use the pointer candidate for unary plus."
clauses = ["over.built"]
mode = "run"
result = 42
*/
int n = 42;
struct C {
  operator int *() const { return &n; }
};
int main() { return *(+C{}); }
