/* cf-test
purpose = "Semantic modules can call imported free functions and function templates, evaluate imported concepts, and read imported constants inside exported templates."
clauses = ["module.interface", "temp.constr.decl"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_cross_base.cppm", "units/semantic_cross_use.cppm"]
*/
import semantic_cross_use;

constexpr int run_all() {
  CrossCalc<int> big{8};
  CrossCalc<signed char> small{2};
  int a = big.compute();   // 2*8 + 2 = 18
  int b = small.compute(); // 2 + 2 = 4
  int c = cross_eval(8);   // (2*8 + 2) + 2 = 20
  return a + b + c;
}

static_assert(run_all() == 42);

int main() { return run_all(); }
