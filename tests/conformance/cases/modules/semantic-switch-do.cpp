/* cf-test
purpose = "Semantic templates support do-while loops and switch statements (including integer and enum cases, fallthrough, default, early return, and switch nested inside a loop)."
clauses = ["module.interface", "stmt.switch", "stmt.do", "dcl.constexpr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_switch_do.cppm"]
*/
import semantic_switch_do;

constexpr int run_all() {
  return do_sum_odd<int>(5) + classify<int>(0) + classify<int>(2) +
         classify<int>(9) + enum_score<int>(Kind::Two) + loop_switch<int>(4);
}

static_assert(run_all() == 42);

int main() { return run_all(); }
