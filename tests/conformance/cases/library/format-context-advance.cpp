/* cf-test
purpose = "advance_to updates the input range and manual indexing excludes automatic indexing."
clauses = ["format.parse.ctx"]
mode = "run"
result = 42
hosted = true
*/
#include <format>
constexpr bool test() {
  std::format_parse_context pc("ab}");
  pc.advance_to(pc.begin() + 2);
  return pc.end() - pc.begin() == 1 && *pc.begin() == '}';
}
static_assert(test());
int main() {
  std::format_parse_context pc("");
  pc.check_arg_id(4);
  try {
    pc.next_arg_id();
  } catch (const std::format_error &) {
    return 42;
  }
  return 1;
}
