/* cf-test
purpose = "Constructor parameters do not shadow names in a member default"
clauses = ["class.base.init","class.mem"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int x = 40;
  int y = x + 2;
  constexpr S(int x) : x(x + 1) {}
};
int main() {
  S s(39);
  return s.y;
}
