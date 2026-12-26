/* cf-test
purpose = "Semantic templates support while and for loops (including local/expression init, omitted condition, break, continue, and early return) in function templates, methods, and constexpr constructors."
clauses = ["module.interface", "stmt.iter", "dcl.constexpr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_loops.cppm"]
*/
import semantic_loops;

constexpr int run_all() {
  int a = gcd_t(18, 12);
  int b = sum_skip_even_until(10, 6);
  int c = expr_init_sum(4);
  int d = open_cond_find(6);
  LoopBox<int> box(4);
  int e = box.step_sum(1);
  return a + b + c + d + e;
}

static_assert(run_all() == 42);

int main() { return run_all(); }
