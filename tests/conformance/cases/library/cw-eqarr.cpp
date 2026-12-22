/* cf-test
purpose = "String literal contents determine wrapper type identity"
clauses = ["const.wrap.class"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <utility>
static_assert(std::is_same_v<decltype(std::cw<"a">), decltype(std::cw<"a">)>);
static_assert(!std::is_same_v<decltype(std::cw<"a">), decltype(std::cw<"b">)>);
int main() { return 42; }
