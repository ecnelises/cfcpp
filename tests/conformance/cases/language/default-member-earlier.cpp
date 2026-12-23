/* cf-test
purpose = "Read an earlier member from both implicit construction and aggregate initialization"
clauses = ["class.mem","class.base.init"]
mode = "run"
result = 42
hosted = false
*/
struct S {
  int a = 40;
  int b = a + 2;
};
constexpr S s{};
static_assert(s.b == 42);
int main() {
  S t;
  return t.b;
}
