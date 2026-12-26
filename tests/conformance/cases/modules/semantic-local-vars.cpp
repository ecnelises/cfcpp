/* cf-test
purpose = "Semantic modules support local const and constexpr variable declarations inside function templates, class template methods, and ordinary exported constexpr functions."
clauses = ["module.interface", "stmt.dcl", "dcl.constexpr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_local_vars.cppm"]
*/
import semantic_local_vars;

static_assert(hyp_sq(3, 4) == 25);
static_assert(ce_local(5) == 9);
static_assert(ce_local(char{5}) == 5);
static_assert(Acc<int>{2}.compute(3) == 8);
static_assert(clamp_abs(-15) == 10);
static_assert(clamp_abs(-4) == 4);
static_assert(clamp_abs(6) == 6);

int main() {
  Acc<int> a{2};
  bool ok = clamp_abs(-15) == 10 && clamp_abs(-4) == 4 && clamp_abs(6) == 6 &&
            ce_local(char{5}) == 5;
  return ok ? hyp_sq(3, 4) + ce_local(5) + a.compute(3) : 1;
}
