/* cf-test
purpose = "A program can select debug string formatting for its own character range."
clauses = ["format.range.fmtstr", "format.range.fmtkind"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <format>
struct Word {
  char data[3];
  const char *begin() const { return data; }
  const char *end() const { return data + 3; }
};
template <>
inline constexpr auto std::format_kind<Word> = std::range_format::debug_string;
int main() {
  Word v{{'a', '\n', 'b'}};
  auto s = std::format("{}", v);
  return s == "\"a\\nb\"" ? 42 : 1;
}
