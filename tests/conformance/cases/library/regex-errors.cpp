/* cf-test
purpose = "Distinguish malformed groups, ranges, escapes, back references and repetition counts."
clauses = ["re.err", "re.badexp", "re.regex.construct"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
namespace rc = std::regex_constants;
bool rejects(const char *s, rc::error_type code) {
  try {
    std::regex r(s);
    return false;
  } catch (const std::regex_error &e) {
    return e.code() == code;
  }
}
int main() {
  if (!rejects("a[", rc::error_brack))
    return 1;
  if (!rejects("[[.wrong.]]", rc::error_collate))
    return 2;
  if (!rejects("[[:bad:]]", rc::error_ctype))
    return 3;
  if (!rejects("a)", rc::error_paren) || !rejects("(?:", rc::error_paren))
    return 4;
  if (!rejects("a{1", rc::error_brace))
    return 5;
  if (!rejects("a{6,4}", rc::error_badbrace))
    return 6;
  if (!rejects("\\", rc::error_escape) || !rejects("\\x6p", rc::error_escape))
    return 7;
  if (!rejects("(a)\\2", rc::error_backref))
    return 8;
  if (!rejects("[z-a]", rc::error_range))
    return 9;
  if (!rejects("a**", rc::error_badrepeat))
    return 10;
  return 42;
}
