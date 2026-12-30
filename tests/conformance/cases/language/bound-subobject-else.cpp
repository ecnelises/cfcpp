/* cf-test
purpose = "Preserve the false arm and evaluate the condition once."
clauses = ["class.temporary", "expr.cond"]
mode = "run"
result = 42
*/
int calls = 0, count = 0;
struct A {
  int n;
  ~A() { ++count; }
};
bool choose() {
  ++calls;
  return false;
}
const int &r = choose() ? A{1}.n : A{42}.n;
int main() { return !count && calls == 1 ? r : 1; }
