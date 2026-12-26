/* cf-test
purpose = "Preserve conditional ternary expressions in DependentValue across semantic modules (free and member functions, variable templates, and template array bounds)."
clauses = ["expr.cond", "dcl.constexpr", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_conditional.cppm"]
*/
import semantic_conditional;

static_assert(abs_val(-42) == 42 && abs_val(42) == 42);
static_assert(clamp(-5, 0, 42) == 0 && clamp(99, 0, 42) == 42 &&
              clamp(21, 0, 42) == 21);
static_assert(Range{10, 52}.span() == 42 && Range{50, 10}.span() == 0);
static_assert(sizeof(ClampedBuf<3>) == 3 * sizeof(int) &&
              sizeof(ClampedBuf<0>) == sizeof(int));
static_assert(weight_v<int> == 42 && weight_v<char> == 7);

int main() {
  int neg = -42;
  Range r{10, 52};
  if (abs_val(neg) != 42 || clamp(100, 0, 42) != 42 || r.span() != 42 ||
      weight_v<int> != 42 || weight_v<char> != 7)
    return 1;
  return r.span();
}
