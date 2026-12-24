/* cf-test
purpose = "Convert class results to size and pointer values."
clauses = ["dcl.pre", "expr.const"]
mode = "diagnose"
code = "E.static_assert"
years = [26]
*/
struct S {
  constexpr operator unsigned long() const { return 2; }
};
struct D {
  constexpr operator const char *() const { return "ok"; }
};
struct M {
  constexpr S size() const { return {}; }
  constexpr D data() const { return {}; }
};
static_assert(false, M{}); // cf-fail
int main() { return 42; }
