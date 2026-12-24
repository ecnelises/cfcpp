/* cf-test
purpose = "Resume a folded literal search at an overlapping prefix after the following class fails."
clauses = ["re.synopt", "re.alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
int main() {
  std::cmatch m;
  std::regex r("AbA([X-Z])", std::regex::icase | std::regex::optimize);
  if (!std::regex_search("ABabAz", m, r))
    return 1;
  if (m.position() != 2 || m[1] != "z")
    return 2;
  if (std::regex_search("ABabAz", r, std::regex_constants::match_continuous))
    return 3;
  if (!std::regex_search("aabc", m, std::regex("abc", std::regex::optimize)))
    return 4;
  if (m[0] != "abc" || m.position() != 1)
    return 5;
  return 42;
}
