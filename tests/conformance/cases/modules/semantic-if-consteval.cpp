/* cf-test
purpose = "Support C++23 if consteval and if !consteval in semantic template bodies"
clauses = ["module.interface", "stmt.if"]
mode = "run"
result = 0
years = [23, 26]
units = ["units/semantic_if_consteval.cppm"]
*/
import semantic_if_consteval;

static_assert(eval_kind(3) == 30);
static_assert(eval_not_consteval(3) == 35);
static_assert(EvalBox<int>{4}.compute(2) == 106);
static_assert(EvalBox<int>{4}.pick() == 40);

int main() {
  volatile int v = 3;
  int x = v;
  EvalBox<int> b{x + 1};
  int a = eval_kind(x);
  int c = eval_not_consteval(x);
  int d = b.compute(2);
  int e = b.pick();
  return (a == 4 && c == 5 && d == 9 && e == 11) ? 0 : 1;
}
