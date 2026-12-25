/* cf-test
purpose = "Preserve constexpr variable templates (including inline constexpr, sizeof, sizeof..., defaults, and simple requires-clauses) across semantic modules."
clauses = ["temp.inst", "temp.constr.decl", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_var_templates.cppm"]
*/
import semantic_var_templates;

static_assert(byte_size_v<int> == sizeof(int));
static_assert(scaled_v<int, 2> == 2 * sizeof(int));
static_assert(scaled_v<char> == 1);
static_assert(arity_v<int, double, char> == 3);
static_assert(pos_v<32> == 42);
static_assert(doubled_v<21> == 42);

int main() {
  const unsigned long *p = &scaled_v<int, 2>;
  if (*p != 2 * sizeof(int) || arity_v<int, double, char> != 3 ||
      byte_size_v<int> != sizeof(int))
    return 1;
  return doubled_v<21>;
}
