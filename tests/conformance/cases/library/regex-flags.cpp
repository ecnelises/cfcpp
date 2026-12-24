/* cf-test
purpose = "Combine syntax and match flags and retain the error code through a catch."
clauses = ["re.synopt", "re.matchflag", "re.err", "re.badexp"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std::regex_constants;
constexpr auto f = icase | optimize;
static_assert(f & icase);
static_assert((f & ~icase) == optimize);
static_assert(match_default == format_default);
int main() {
  auto flags = match_any;
  flags |= match_not_eol;
  if (!(flags & match_any))
    return 1;
  try {
    throw std::regex_error(error_brack);
  } catch (const std::regex_error &e) {
    return e.code() == error_brack && e.what()[0] ? 42 : 2;
  }
  return 3;
}
