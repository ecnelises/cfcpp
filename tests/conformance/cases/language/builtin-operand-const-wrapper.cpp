/* cf-test
purpose = "A const wrapper can still supply a mutable reference."
clauses = ["over.built"]
mode = "run"
result = 42
*/
struct C {
  mutable int n = 41;
  operator int &() const { return n; }
};
int main() {
  const C c{};
  return ++c;
}
