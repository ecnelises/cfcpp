/* cf-test
purpose = "Reflect on concrete class template specializations imported through a module."
clauses = ["meta.reflection.substitute", "module.import"]
mode = "run"
result = 42
years = [26]
units = ["units/concrete.cppm"]
*/
#include <meta>
import concrete;

using namespace std::meta;
constexpr auto pair_info = ^^api::Box<int, 2>;
static_assert(template_of(pair_info) == ^^api::Box);
static_assert(template_arguments_of(pair_info).size() == 2);
static_assert(template_arguments_of(pair_info)[0] == ^^int);
static_assert(extract<int>(template_arguments_of(pair_info)[1]) == 2);
static_assert(dealias(^^api::IntPair) == pair_info);
static_assert(
    nonstatic_data_members_of(pair_info, access_context::current()).size() ==
    1);

constexpr bool ok = template_of(pair_info) == ^^api::Box &&
                    extract<int>(template_arguments_of(pair_info)[1]) == 2;

int main() { return ok ? 42 : 1; }
