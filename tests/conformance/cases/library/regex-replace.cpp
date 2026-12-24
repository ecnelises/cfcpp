/* cf-test
purpose = "Apply ECMAScript and sed substitutions with first-only and no-copy flags."
clauses = ["re.alg.replace", "re.results.form", "re.matchflag"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
using namespace std::regex_constants;
int main() {
  regex e("([a-z]+)([0-9]+)");
  string s = "!cat4*dog12.";
  if (regex_replace(s, e, "$2:$1") != "!4:cat*12:dog.")
    return 1;
  if (regex_replace(s, e, string("[\\2\\1&]"), format_sed) !=
      "![4catcat4]*[12dogdog12].")
    return 2;
  if (regex_replace(s.c_str(), e, "#<$&>", format_no_copy) != "#<cat4>#<dog12>")
    return 3;
  if (regex_replace(s.c_str(), e, string("X"), format_first_only) !=
      "!X*dog12.")
    return 4;
  if (regex_replace("abc", regex(""), "-") != "-a-b-c-")
    return 5;
  if (regex_replace("abc", e, "X", format_no_copy) != "")
    return 6;
  char result[15]{};
  auto out = regex_replace(result, s.begin(), s.end(), e, "<$1>",
                           format_first_only | format_no_copy);
  if (out != result + 5 || string(result) != "<cat>")
    return 7;
  return 42;
}
