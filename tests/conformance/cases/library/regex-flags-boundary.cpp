/* cf-test
purpose = "Apply anchor overrides and prefer the actual preceding character when supplied."
clauses = ["re.matchflag", "re.grammar"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  const char *s = "xabc";
  if (regex_search(s + 1, regex("^a"), rc::match_not_bol))
    return 1;
  if (regex_search(s + 1, regex("c$"), rc::match_not_eol))
    return 2;
  if (regex_search(s + 1, regex("\\ba"), rc::match_not_bow))
    return 3;
  if (regex_search(s + 1, regex("c\\b"), rc::match_not_eow))
    return 4;
  if (!regex_search(s + 1, regex("\\Ba"), rc::match_prev_avail))
    return 5;
  if (regex_search(s + 1, regex("\\ba"), rc::match_prev_avail))
    return 6;
  s = " abc";
  if (!regex_search(s + 1, regex("\\ba"),
                    rc::match_not_bow | rc::match_prev_avail))
    return 7;
  if (regex_search(s, regex("a"), rc::match_continuous))
    return 8;
  if (regex_search(s, regex("^"), rc::match_not_null))
    return 9;
  return 42;
}
