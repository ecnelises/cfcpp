/* cf-test
purpose = "Semantic modules support mutating statement sequences, compound assignments, increment/decrement, one-armed if statements, and void-returning constexpr methods and function templates."
clauses = ["module.interface", "dcl.constexpr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_mutating_methods.cppm"]
*/
import semantic_mutating_methods;

constexpr int run_all() {
  Accumulator<int> a;
  a.add(10);
  a.clamp_min(20);
  int mid = a.add_and_get(10);
  a.apply_step(25, 2);
  a.apply_step(35, 1);
  int after_abs = a.add_abs_and_get(-3);
  a.skip_zero_add(0);
  a.skip_zero_add(2);
  a.count_neg_only(-1);
  a.count_neg_only(2);
  int extra = 0;
  add_to(&extra, 12);
  bump_if_pos(&extra, -5);
  bump_if_pos(&extra, 0);
  return a.steps() == 7 && mid == 30 && after_abs == 38 && extra == 12
             ? a.get()
             : 1;
}

static_assert(run_all() == 42);

int main() { return run_all(); }
