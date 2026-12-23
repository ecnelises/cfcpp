/* cf-test
purpose = "Use the complete size of the surrounding class in a member default"
clauses = ["class.mem","expr.sizeof"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int n = sizeof(S);
  int m = 42;
};
int main() {
  S s{};
  return s.n == sizeof(S) ? s.m : 0;
}
