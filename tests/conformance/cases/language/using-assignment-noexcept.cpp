/* cf-test
purpose = "Preserve non-throwing status in both assignment spellings."
clauses = ["class.copy.assign", "except.spec"]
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
  static_assert(noexcept(obj = src));
  static_assert(noexcept(obj.operator=(src)));
  obj = src;
  return obj.n + obj.extra;
}
