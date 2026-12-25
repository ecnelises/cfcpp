/* cf-test
purpose = "Both forms of direct member initialization and a new-expression apply the special bool rule."
clauses = ["dcl.init", "class.base.init", "expr.new"]
mode = "run"
result = 42
hosted = true
*/
struct Flags {
  bool a{nullptr};
  bool b;
  bool c;
  constexpr Flags() : b(nullptr), c{nullptr} {}
};
static_assert(!Flags{}.a && !Flags{}.b && !Flags{}.c);
int main() {
  bool* x = new bool(nullptr);
  bool* y = new bool{nullptr};
  int result = *x || *y ? 0 : 42;
  delete x;
  delete y;
  return result;
}
