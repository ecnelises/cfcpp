/* cf-test
purpose = "Use the accessible path to a shared static declaration."
clauses = ["class.access.base"]
mode = "run"
result = 42
*/
struct B {
  static constexpr int n = 42;
};
class D : B {};
struct E : B {};
struct F : D, E {};
int main() { return F::B::n; }
