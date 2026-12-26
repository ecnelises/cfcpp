/* cf-test
purpose = "Reach a reflection-generated explicit specialization through a re-export and keep the primary available to other arguments."
clauses = ["module.reach", "temp.expl.spec", "meta.reflection.define.aggregate", "meta.reflection.substitute"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/injected_slot.cppm", "units/injected_slot_bridge.cppm"]
*/
#include <meta>
import injected_slot_bridge;
using namespace std::meta;

constexpr auto primary = ^^Slot;
constexpr auto argument = ^^int;
constexpr auto pair = substitute(primary, {argument});
static_assert(pair == ^^Slot<int>);
static_assert(template_of(pair) == primary);
static_assert(template_arguments_of(pair)[0] == ^^int);
static_assert(size_of(pair) == sizeof(int) * 2);
constexpr auto members = std::define_static_array(
    nonstatic_data_members_of(pair, access_context::current()));
static_assert(members.size() == 2 && identifier_of(members[0]) == "key" &&
              identifier_of(members[1]) == "value");
static_assert(parent_of(members[1]) == pair);
static_assert(seed.key == 17 && seed.value == 22);
int main() {
  Slot<char> other{3};
  Slot<int> p = seed;
  return read(p) + other.original;
}
