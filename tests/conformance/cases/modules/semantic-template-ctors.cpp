/* cf-test
purpose = "Preserve constexpr, explicit, defaulted, and deleted constructors with member and base initializer lists in semantic class templates."
clauses = ["class.ctor", "class.base.init", "module.interface"]
years = [20, 23, 26]
mode = "run"
result = 42
units = ["units/semantic_template_ctors.cppm"]
*/
import semantic_template_ctors;

static_assert(Box<int, 2>(10).get() == 12);
static_assert(Box<int, 2>(10).get_tag() == 7);
static_assert(Box<int>(40, 2).get() + Box<int>(40, 2).get_tag() == 42);
static_assert(Box<int>().get_tag() == 7);
static_assert(NonCopy<int>(42).get() == 42);
static_assert(Derived<int>(10, 31).a + Derived<int>(10, 31).get_v() == 42);
static_assert(Wrap<Base, int>(20, 22).a + Wrap<Base, int>(20, 22).get_v() == 42);

int main() {
  Box<int, 2> b(10);
  Box<int> b2(30, 12);
  Box<int> def;
  NonCopy<int> nc(42);
  Derived<int> d(10, 31);
  Wrap<Base, int> w(20, 22);
  if (b.get() != 12 || b.get_tag() != 7 || b2.get() + b2.get_tag() != 42 ||
      def.get_tag() != 7 || nc.get() != 42 || d.a + d.get_v() != 42 ||
      w.a + w.get_v() != 42)
    return 1;
  return w.a + w.get_v();
}
