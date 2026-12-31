/* cf-test
purpose = "Choose value initialization, a cast or a constructor after argument expansion in a functional conversion."
clauses = ["module.import", "expr.type.conv", "temp.variadic"]
units = ["units/semantic_construct_args.cppm"]
mode = "run"
result = 42
*/
import semantic_construct_args;
struct Pair {
  int x, y;
  constexpr explicit Pair(int a, int b) : x(a), y(b) {}
  constexpr int sum() const { return x + y; }
};
static_assert(make_value<int>() == 0);
static_assert(make_value<int>(9) == 9);
static_assert(make_value<Pair>(13, 29).sum() == 42);
static_assert(integer<int>(short(7)) == 7);
static_assert(zero<int>() == 0);
int main() { discard(1); return pair_sum<Pair>(40); }
