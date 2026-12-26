/* cf-test
purpose = "Semantic modules support calling module-local function templates (deduced and with explicit template arguments) and overloaded functions from semantic templates and methods."
clauses = ["module.interface", "temp.fct", "temp.deduct"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_calls.cppm"]
*/
import semantic_template_calls;

static_assert(quad(3) == 12);
static_assert(explicit_call<int>(2) == 7);
static_assert(dispatch(1) == 11);
static_assert(dispatch(short{1}) == 2);
static_assert(Calc<int>{5}.twice() == 10);
static_assert(Calc<int>{3}.boosted() == 7);

int main() {
  Calc<int> c{2};
  bool ok = dispatch(short{1}) == 2 && c.twice() == 4;
  return ok ? quad(3) + explicit_call<int>(2) + dispatch(8) + c.boosted() : 1;
}
