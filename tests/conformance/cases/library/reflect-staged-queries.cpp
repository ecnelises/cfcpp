/* cf-test
purpose = "Keep staged define_aggregate records incomplete to queries in the same consteval block until commit"
clauses = ["expr.const.reflect", "meta.reflection.define.aggregate", "meta.reflection.queries", "meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Staged;
consteval {
  define_aggregate(^^Staged, {data_member_spec(^^int, {.name = "a"}),
                              data_member_spec(^^int, {.name = "b"})});
  if (is_complete_type(^^Staged))
    throw 1;
  if (is_enumerable_type(^^Staged))
    throw 2;
  if (!is_class_type(^^Staged))
    throw 3;
  try {
    (void)size_of(^^Staged);
    throw 4;
  } catch (const exception &) {
  }
  try {
    (void)alignment_of(^^Staged);
    throw 5;
  } catch (const exception &) {
  }
  try {
    (void)nonstatic_data_members_of(^^Staged, access_context::current());
    throw 6;
  } catch (const exception &) {
  }
  try {
    (void)is_aggregate_type(^^Staged);
    throw 7;
  } catch (const exception &) {
  }
}
static_assert(is_complete_type(^^Staged));
static_assert(is_enumerable_type(^^Staged));
static_assert(size_of(^^Staged) == 2 * sizeof(int));
static_assert(is_aggregate_type(^^Staged));
int main() {
  Staged s{19, 23};
  return s.a + s.b;
}
