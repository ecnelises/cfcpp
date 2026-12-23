/* cf-test
purpose = "Before C++26 a virtual base prevents constant initialization of an implicit class object."
clauses = ["dcl.constexpr","expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [20,23]
*/
struct V {
  int n = 42;
};
struct D : virtual V {};
constexpr D d{}; // cf-fail
static_assert(d.n == 42);
int main() { return d.n; }
