/* cf-test
purpose = "Distinguish line boundaries inside a sequence from the ends of the search range."
clauses = ["re.synopt", "re.matchflag", "re.grammar"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  const wchar_t *s = L"0\rOne\u20282\nend";
  wregex word(L"^one$", rc::icase | rc::multiline);
  wcmatch m;
  if (!regex_search(s, m, word, rc::match_not_bol | rc::match_not_eol) ||
      m.position() != 2)
    return 1;
  if (!regex_search(s + 2, m, word, rc::match_prev_avail | rc::match_not_bol))
    return 2;
  if (regex_search(s, wregex(L"^One$")))
    return 3;
  if (regex_search(s, wregex(L"^One$", rc::extended | rc::multiline)))
    return 4;
  if (regex_match(L"\u2029", wregex(L".")))
    return 5;
  return 42;
}
