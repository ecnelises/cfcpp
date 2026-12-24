/* cf-test
purpose = "Expand prefix, suffix, dollars, optional groups, escaped ampersands and two-digit references."
clauses = ["re.results.form", "re.matchflag"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  cmatch m;
  if (!regex_search("+abcdefghij!", m,
                    regex("(a)(b)(c)(d)(e)(f)(g)(h)(i)(j)(k)?")))
    return 1;
  if (m.format("$"
               "\x60"
               "$10:$01:$11:$'$$") != "+j:a::!$")
    return 2;
  if (m.format("\\1\\&\\3\\\\&", rc::format_sed) != "a&c\\abcdefghij")
    return 3;
  string s;
  const char fmt[] = {'$', '2', 0, '$', '9'};
  m.format(back_inserter(s), fmt, fmt + 5);
  if (s.size() != 3 || s[0] != 'b' || s[1] != 0 || s[2] != 'i')
    return 4;
  string t;
  m.format(back_inserter(t), string("$1-$2"));
  return t == "a-b" ? 42 : 5;
}
