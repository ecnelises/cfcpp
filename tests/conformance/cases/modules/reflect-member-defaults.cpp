/* cf-test
purpose = "Preserve default member initializer metadata across semantic module import for C++26 reflection."
clauses = ["meta.reflection.queries", "module.import"]
mode = "run"
result = 42
years = [26]
units = ["units/defaults.cppm"]
*/
#include <meta>
import defaults;

using namespace std::meta;
constexpr auto cfg_members =
    define_static_array(nonstatic_data_members_of(^^cfg::Config, access_context::current()));
static_assert(has_default_member_initializer(cfg_members[0]));
static_assert(has_default_member_initializer(cfg_members[1]));
static_assert(has_default_member_initializer(cfg_members[3]));
constexpr auto cell_members = define_static_array(
    nonstatic_data_members_of(^^cfg::Cell<int, 5>, access_context::current()));
static_assert(!has_default_member_initializer(cell_members[0]));
static_assert(has_default_member_initializer(cell_members[1]));
static_assert(has_default_member_initializer(cell_members[2]));

int main() { return 42; }
