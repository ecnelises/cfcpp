/* cf-test
purpose = "Bind a const source to implicit base copy."
clauses = ["class.copy.assign"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  const Base &b = src;
  obj = b;
  return obj.n + obj.extra;
}
