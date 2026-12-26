/* cf-test
purpose = "Preserve static_cast and single-token scalar/template-parameter functional casts in DependentValue and semantic modules."
clauses = ["expr.static.cast", "expr.type.conv", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_casts.cppm"]
*/
import semantic_casts;

static_assert(type_width_v<int> == static_cast<int>(sizeof(int)));
static_assert(fn_width_v<long long> == int(sizeof(long long)));
static_assert(color_of_v<2> == Color::Green);
static_assert(green_code_v == 2);
static_assert(Caster<int>::width == static_cast<int>(sizeof(int)));
static_assert(Caster<int>::tag == int(sizeof(int)) + 2);
static_assert(Caster<int, 12>{}.from_n() == 12);
static_assert(Caster<int, 12>{}.cast_arg(30) == 42);
static_assert(trunc_add(3.9, 39) == 42);
static_assert(ratio(5, 2) == 2.5);
static_assert(Math{40}.trunc_with(2.8) == 42);

int main() {
  if (type_width_v<int> != int(sizeof(int)) ||
      fn_width_v<double> != static_cast<int>(sizeof(double)) ||
      color_of_v<3> != Color::Blue || green_code_v != 2)
    return 1;
  Caster<int, 12> c{};
  if (c.from_n() != 12 || c.cast_arg(30) != 42 || ratio(5, 2) != 2.5 ||
      trunc_add(3.9, 39) != 42)
    return 2;
  return Math{40}.trunc_with(2.8);
}
