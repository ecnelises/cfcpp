/* cf-test
purpose = "Determine the default range kind and disable recursive and incompatible string ranges."
clauses = ["format.range.fmtkind", "format.formattable"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
#include <map>
#include <set>
#include <vector>
struct R {
  R *begin();
  R *end();
};
static_assert(std::format_kind<R> == std::range_format::disabled);
static_assert(!std::formattable<R, char>);
static_assert(std::format_kind<std::vector<int>> ==
              std::range_format::sequence);
static_assert(std::format_kind<std::pair<int, int>[2]> ==
              std::range_format::sequence);
static_assert(std::format_kind<std::map<int, int>> == std::range_format::map);
static_assert(std::format_kind<std::set<int>> == std::range_format::set);
static_assert(!std::formattable<std::string, wchar_t>);
static_assert(!std::formattable<std::wstring, char>);
int main() { return 42; }
