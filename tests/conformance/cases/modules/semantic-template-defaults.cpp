/* cf-test
purpose = "Preserve parameter default arguments on semantic class-template constructors, methods, and free function templates."
clauses = ["dcl.fct.default", "module.interface", "temp.param", "temp.deduct.call"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_defaults.cppm"]
*/
import semantic_template_defaults;

static_assert(Counter<int>{}.plus() == 12);
static_assert(Counter<int, 40>{}.plus() == 42);
static_assert(Counter<int>{30}.plus(6, 2) == 42);
static_assert(Counter<int>{30}.plus(12) == 42);
static_assert(shift(40) == 42);
static_assert(shift(30, 12) == 42);
static_assert(scale_add(13) == 42);
static_assert(scale_add<int, 4>(10) == 44);
static_assert(scale_add<int, 4>(10, 2) == 42);
static_assert(converted(42L) == 42);
static_assert(Convert<>{}.to(42L) == 42);
static_assert(Convert<int, int, bool>{}.count() == 2);

int main() {
  Counter<int, 40> c{};
  Counter<int> c2(30);
  if (c.plus() != 42 || c2.plus(6, 2) != 42 || c2.plus(12) != 42 ||
      shift(40) != 42 || shift(30, 12) != 42 || scale_add(13) != 42 ||
      scale_add<int, 4>(10, 2) != 42)
    return 1;
  return shift(40);
}
