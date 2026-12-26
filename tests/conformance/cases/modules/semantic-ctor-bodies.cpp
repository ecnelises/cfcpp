/* cf-test
purpose = "Semantic class templates support non-empty constexpr constructor bodies with mutations, conditionals, local variables, helper method calls, and delegating constructors."
clauses = ["module.interface", "class.ctor", "dcl.constexpr"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_ctor_bodies.cppm"]
*/
import semantic_ctor_bodies;

constexpr int run_all() {
  Bounded<int> b1(30, 12);
  Bounded<int> b2(10);
  Bounded<int> b3(3, 5, true);
  if (b1.adj() != 1 || b2.adj() != 1 || b3.adj() != 1)
    return 1;
  return b1.get() + b2.get() + b3.total_with_forward();
}

static_assert(run_all() == 42);

int main() { return run_all(); }
