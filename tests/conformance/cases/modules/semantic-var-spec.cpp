/* cf-test
purpose = "Preserve explicit specializations of constexpr variable templates (scalars, NTTPs, enums, and floating-point) across semantic modules."
clauses = ["temp.expl.spec", "temp.inst", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_var_spec.cppm"]
*/
import semantic_var_spec;

static_assert(kind_v<int> == 42 && kind_v<char> == 7 && kind_v<double> == 1);
static_assert(step_v<0> == 42 && step_v<5> == 10);
static_assert(tag_v<int> == Tag::Int && tag_v<double> == Tag::Other);
static_assert(scale_v<int> == 2.5 && scale_v<char> == 1.0);

int main() {
  const int *sp = &step_v<0>;
  if (*sp != 42 || kind_v<char> != 7 || kind_v<double> != 1 ||
      tag_v<int> != Tag::Int || scale_v<int> != 2.5)
    return 1;
  return kind_v<int>;
}
