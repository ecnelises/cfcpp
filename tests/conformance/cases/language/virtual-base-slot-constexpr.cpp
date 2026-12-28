/* cf-test
purpose = "Materialize several shared bases with distinct construction and access order in a constant object."
clauses = ["class.mi", "expr.const", "dcl.constexpr"]
years = [26]
mode = "run"
result = 42
*/
struct Root {
  int value = 20;
};
struct Extra {
  int n = 12;
};
struct Arm : virtual Root {
  int x = 10;
};
struct Top : virtual Extra, Arm {};
constexpr Top top{};
constexpr int get(const Arm &arm) { return arm.value + arm.x; }
static_assert(get(top) + top.n == 42);
int main() { return get(top) + top.n; }
