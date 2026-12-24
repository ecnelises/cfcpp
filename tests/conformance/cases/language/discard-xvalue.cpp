/* cf-test
purpose = "Materialize and destroy a temporary once even when a discarded xvalue denotes its member."
clauses = ["expr.context", "class.temporary"]
mode = "run"
result = 42
*/
struct R {
  int &n;
  int x;
  constexpr R(int &count) : n(count) {}
  constexpr ~R() { ++n; }
};
constexpr int test() {
  int count = 40;
  R(count).x;
  static_cast<void>(R(count).x);
  return count;
}
static_assert(test() == 42);
int main() { return test(); }
