/* cf-test
purpose = "Materialize a constant object with a self-relative virtual base address."
clauses = ["class.mi","dcl.constexpr","expr.const"]
mode = "run"
result = 42
years = [26]
*/
struct V {
  int n = 42;
};
struct D : virtual V {};
constexpr D d{};
static_assert(d.n == 42);
int main() { return d.n; }
