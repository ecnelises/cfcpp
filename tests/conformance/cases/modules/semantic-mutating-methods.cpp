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
  int extra = 0;
  add_to(&extra, 12);
  bump_if_pos(&extra, -5);
  bump_if_pos(&extra, 0);
  return a.steps() == 2 && mid == 30 ? a.get() + extra : 1;
}

static_assert(run_all() == 42);

int main() { return run_all(); }
