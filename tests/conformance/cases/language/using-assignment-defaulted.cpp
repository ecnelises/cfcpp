/* cf-test
purpose = "Keep the base overload beside a defaulted derived copy."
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
  D &operator=(const D &) = default;
};
int main() {
  Base src{20};
  D obj{{0}, 22};
  obj = src;
  return obj.n + obj.extra;
}
