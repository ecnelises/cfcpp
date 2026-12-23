/* cf-test
purpose = "An unknown reference data member cannot be loaded as a known binding."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  int &r;
};
constexpr int answer(int &) { return 42; }
void f(X &x) { static_assert(answer(x.r) == 42); } // cf-fail
int main() { return 42; }
