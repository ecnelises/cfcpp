/* cf-test
purpose = "Invalid encoded member names raise reflection exceptions without invoking source translation phases."
clauses = ["meta.reflection.define.aggregate", "meta.reflection.exception", "lex.name"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
consteval bool rejected(std::string_view name) {
  try {
    data_member_spec(^^int, {.name = name});
  } catch (const exception &e) {
    return e.from() == ^^data_member_spec;
  }
  return false;
}
static_assert(rejected(std::string_view("\xff", 1)));
static_assert(rejected(std::string_view("a\0b", 3)));
static_assert(rejected("e\xcc\x81"));
static_assert(rejected("2x") && rejected("and") && rejected("/*"));
static_assert(rejected(R"(\u03b1)"));
struct Item;
consteval {
  define_aggregate(^^Item, {data_member_spec(^^int, {.name = u8"\u00e9"})});
}
int main() { return Item{42}.\u00e9; }
