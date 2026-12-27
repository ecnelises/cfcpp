/* cf-test
purpose = "Reject reference and array annotation inputs before conversion to a value, and intern valid descriptions by the converted constant."
clauses = ["meta.reflection.define.aggregate", "meta.reflection.exception", "expr.const.reflect"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
constexpr int value = 42;
constexpr const int &alias = value;
constexpr int numbers[] = {42};
consteval info describe(info a) {
  return data_member_spec(^^int, {.name = "x", .annotations = {a}});
}
consteval bool rejected(info a) {
  try {
    describe(a);
  } catch (const exception &e) {
    return e.from() == ^^data_member_spec;
  }
  return false;
}
static_assert(rejected(^^alias) && rejected(^^numbers) && rejected(^^int));
static_assert(describe(^^value) == describe(reflect_constant(42)));
struct S;
consteval { define_aggregate(^^S, {describe(^^value)}); }
int main() { return extract<int>(annotations_of(^^S::x)[0]); }
