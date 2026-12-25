/* cf-test
purpose = "Allow an enclosing class to inject a definition of its nested class"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Container {
  struct Item;
  consteval {
    define_aggregate(^^Item, {data_member_spec(^^int, {.name = "n"})});
  }
};
int main() { return Container::Item{42}.n; }
