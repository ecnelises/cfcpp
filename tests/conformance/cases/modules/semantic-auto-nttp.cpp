/* cf-test
purpose = "Support placeholder auto non-type template parameters in semantic modules"
clauses = ["module.interface", "temp.param", "dcl.spec.auto"]
mode = "run"
result = 0
years = [20, 23, 26]
units = ["units/semantic_auto_nttp.cppm"]
*/
#include <type_traits>
import semantic_auto_nttp;

static_assert(as_int_v<42> == 42);
static_assert(as_int_v<42L> == 42);
static_assert(as_int_v<true> == 1);
static_assert(as_int_v<Tag::Hi> == 32);
static_assert(std::is_same_v<decltype(identity_v<42>), const int>);
static_assert(std::is_same_v<decltype(identity_v<true>), const bool>);
static_assert(identity_v<42> == 42);
static_assert(std::is_same_v<decltype(AutoHolder<3.5>::value), const double>);
static_assert(AutoHolder<Tag::Hi>::value == Tag::Hi);
static_assert(AutoBox<>::value == 42);
static_assert(AutoBox<Tag::Lo>::value == 10);
static_assert(AutoBox<7>().get() == 7);
static_assert(auto_sum_v<10, 20L, true, Tag::Lo> == 41);
static_assert(add_auto<Tag::Hi>(10) == 42);
static_assert(wide_val_v<42> == 42);
static_assert(wide_add<32>(10) == 42);

int main() {
  AutoBox<> b{};
  return (b.get() == 42 && add_auto<Tag::Hi>(10) == 42 &&
          auto_sum_v<10, 20L, 2, Tag::Lo> == 42 &&
          identity_v<42> == 42 && AutoHolder<Tag::Hi>::value == Tag::Hi &&
          wide_val_v<42> == 42 && wide_add<32>(10) == 42)
             ? 0
             : 1;
}
