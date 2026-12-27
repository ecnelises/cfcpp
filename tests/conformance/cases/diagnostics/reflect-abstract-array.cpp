/* cf-test
purpose = "An injected array member cannot contain abstract class objects."
clauses = ["meta.reflection.define.aggregate"]
mode = "diagnose"
years = [26]
code = "E.constexpr"
*/
#include <meta>
struct Base { virtual void f() = 0; };
using Array = Base[2];
struct Target;
consteval { // cf-fail
  std::meta::define_aggregate(^^Target, {std::meta::data_member_spec(^^Array, {.name="items"})});
}
