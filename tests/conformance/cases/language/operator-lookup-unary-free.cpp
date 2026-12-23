/* cf-test
purpose = "Prefer binding a mutable reference to adding const to the object."
clauses = ["over.unary","over.match.best"]
mode = "run"
result = 42
*/
struct X {
  int operator-() const { return 1; }
};
int operator-(X &) { return 42; }
int main() {
  X x;
  return -x;
}
