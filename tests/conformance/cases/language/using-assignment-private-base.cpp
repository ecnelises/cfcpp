/* cf-test
purpose = "Introduce a public assignment across private inheritance."
clauses = ["namespace.udecl", "class.access.base"]
mode = "run"
result = 42
*/
struct B {
  int n;
};
struct D : private B {
  using B::operator=;
  int read() const { return n; }
};
int main() {
  D d;
  d = B{42};
  return d.read();
}
