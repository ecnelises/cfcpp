/* cf-test
purpose = "Select a const rvalue constructor for a const local."
clauses = ["expr.prim.id.unqual"]
mode = "run"
result = 42
*/
struct X {};
struct Y {
  int n;
  Y(const X &) : n(1) {}
  Y(const X &&) : n(42) {}
};
Y f() {
  const X a{};
  return a;
}
int main() { return f().n; }
