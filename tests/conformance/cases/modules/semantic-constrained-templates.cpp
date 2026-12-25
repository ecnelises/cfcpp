/* cf-test
purpose = "Preserve constrained alias and class templates (using DependentValue requires-clauses including pack sizeof...) across semantic modules."
clauses = ["temp.constr.decl", "temp.alias", "temp.class", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_constrained_templates.cppm"]
*/
import semantic_constrained_templates;

static_assert(sizeof(Always<int>) == sizeof(int));
static_assert(sizeof(SmallBuf<4>) == 4 * sizeof(int));
static_assert(sizeof(WideHead<int, double>) == sizeof(int));

constexpr Bounded<int, 3> b{{10, 12, 17}};
static_assert(b.data[0] + b.data[1] + b.data[2] + b.sum == 42);

constexpr BigBox box{42};
static_assert(box.value == 42);

int main() {
  Bounded<int, 3> rt{{10, 12, 17}};
  BigBox rb{42};
  if (rt.data[0] + rt.data[1] + rt.data[2] + rt.sum != 42)
    return 1;
  return rb.value;
}
