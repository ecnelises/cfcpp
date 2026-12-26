/* cf-test
purpose = "Preserve simple return-expression constexpr, consteval, and inline function templates (deduction, default NTTPs, constraints, overloads, mixed non-template overloads, packs, and aggregate returns) in semantic modules."
clauses = ["temp.fct", "temp.deduct", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_func_templates.cppm"]
*/
import semantic_func_templates;

static_assert(add(20, 22) == 42);
static_assert(max_of(10, 42) == 42);
static_assert(scale(21) == 42);
static_assert(scale<int, 3>(14) == 42);
static_assert(wide_id(42) == 42);
static_assert(twice(21) == 42);
static_assert(byte_size(42) == int(sizeof(int)));
static_assert(pack_count<int, double, char>() == 3);
static_assert(pick(42) == 42);
static_assert(pick(20, 22) == 42);
static_assert(bump(32) == 42);
static_assert(bump(41L) == 42L);
static_assert(make_pair(20, 22).first + make_pair(20, 22).second == 42);

int main() {
  auto p = make_pair(20, 22);
  if (add(20, 22) != 42 || max_of(10, 42) != 42 || scale(21) != 42 ||
      scale<int, 3>(14) != 42 || wide_id(42) != 42 ||
      byte_size(42) != int(sizeof(int)) ||
      pack_count<int, double, char>() != 3 || pick(42) != 42 ||
      pick(20, 22) != 42 || bump(32) != 42 || bump(41L) != 42L)
    return 1;
  return p.first + p.second;
}
