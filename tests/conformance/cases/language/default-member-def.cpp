/* cf-test
purpose = "Evaluate member defaults from a defaulted constructor"
clauses = ["class.default.ctor","class.base.init"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int i = 40;
  int j = i + 2;
  S() = default;
};
int main() {
  S s;
  return s.j;
}
