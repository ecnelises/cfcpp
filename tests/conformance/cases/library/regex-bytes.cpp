/* cf-test
purpose = "Keep embedded nulls and distinguish escaped code units from syntax."
clauses = ["re.grammar", "re.regex.construct", "re.alg.match"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;
namespace rc = std::regex_constants;

int main() {
  const char s[] = {'a', 0, 'b'};
  regex zeros(s, 3);
  if (!regex_match(s, s + 3, zeros) || regex_match(s, zeros))
    return 1;
  if (!regex_match(s, s + 3, regex("\\x61\\0\\u0062")))
    return 2;
  if (!regex_match("\x1a\b", regex("\\cZ[\\b]")))
    return 3;
  if (!regex_match("a[?]", regex("a\\[\\?\\]")))
    return 4;
  if (!regex_match("\n", regex("[^]")) || regex_match("a", regex("[]")))
    return 5;
  if (!regex_match("\xff", regex("\\xff")))
    return 6;
  try {
    regex invalid("\\u1000");
    return 7;
  } catch (const regex_error &e) {
    return e.code() == rc::error_escape ? 42 : 8;
  }
}
