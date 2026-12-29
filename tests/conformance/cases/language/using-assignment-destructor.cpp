/* cf-test
purpose = "A user-declared destructor suppresses move but leaves implicit copy."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Base {
  int n;
  ~Base() {}
};
struct D : Base {
  using Base::operator=;
  int extra;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src;
  return obj.n + obj.extra;
}
