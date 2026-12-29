/* cf-test
purpose = "Reuse both assignment levels across interleaved copies."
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
  obj = src;
  D copy = obj;
  obj = Base{0};
  obj = copy;
  return obj.n + obj.extra;
}
