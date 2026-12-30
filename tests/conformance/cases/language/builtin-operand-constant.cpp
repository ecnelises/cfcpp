/* cf-test
purpose = "Evaluate a conversion and complement during constant evaluation."
clauses = ["over.built", "expr.const"]
mode = "run"
result = 42
*/
struct C {
  constexpr operator int() const { return ~42; }
};
static_assert(~C{} == 42);
int main() { return ~C{}; }
