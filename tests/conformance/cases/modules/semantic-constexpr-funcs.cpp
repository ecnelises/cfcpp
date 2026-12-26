/* cf-test
purpose = "Preserve simple return-expression constexpr, consteval, and inline free functions across semantic modules."
clauses = ["dcl.constexpr", "dcl.inline", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_constexpr_funcs.cppm"]
*/
import semantic_constexpr_funcs;

static_assert(add(20, 22) == 42);
static_assert(twice_plus(20) == 42);
static_assert(compile_only(14) == 42);
static_assert(make_pair(19, 23).x + make_pair(19, 23).y == 42);
static_assert(widen(42) == 42L);

int main() {
  int v = 10;
  Pair p = make_pair(19, 23);
  if (add(v, 32) != 42 || twice_plus(20) != 42 || runtime_inline(40) != 42 ||
      p.x + p.y != 42 || widen(42) != 42L)
    return 1;
  return from_provider(40);
}
