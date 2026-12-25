/* cf-test
purpose = "Preserve explicit class template specializations (with custom layouts, bases, constructors, methods, defaulted equality, and non-exported aliases) across semantic module interfaces."
clauses = ["temp.expl.spec", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_explicit_spec.cppm"]
*/
import semantic_explicit_spec;

static_assert(Box<int>::magic == 42);
static_assert(*Box<int>::seed_ptr == 42);
static_assert(sizeof(Box<int>) == 2 * sizeof(int));
static_assert(sizeof(Box<double>) == sizeof(double));
constexpr Box<int> cb1{};
constexpr Box<int> cb2{20, 22};
static_assert(cb1 == cb2);
static_assert(cb1.a + cb1.b == 42);
static_assert(Box<long>{}.tag + Box<long>{}.extra == 42);
static_assert(IntHidden{}.val == 42);

int main() {
  Box<int> b{};
  Box<double> d{3.5};
  Box<long> bl{};
  IntHidden h{};
  if (d.v != 3.5 || bl.tag + bl.extra != 42 || h.val != 42 ||
      *Box<int>::seed_ptr != 42)
    return 1;
  return b.a + b.b;
}
