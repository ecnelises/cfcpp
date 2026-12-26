/* cf-test
purpose = "Use unsigned character values only for numeric presentations of character arguments."
clauses = ["format.string.std", "format.functions"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_format_uchar = 202311, __cpp_lib_constexpr_format = 202511}
*/
#include <format>
static_assert(__cpp_lib_format_uchar >= 202311L &&
              __cpp_lib_constexpr_format >= 202511L);

constexpr bool check(char c) {
  return std::format("{:x} {:d} {:o}", c, c, c) == "ff 255 377" &&
         std::format("{:x}", static_cast<signed char>(-1)) == "-1" &&
         std::format("{0:c} {0:x}", c)[0] == c;
}
static_assert(check(static_cast<char>(-1)));
int main() { return check(static_cast<char>(-1)) ? 42 : 1; }
