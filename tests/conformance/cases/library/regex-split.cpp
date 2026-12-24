/* cf-test
purpose = "Emit interior empty fields, a suffix when no delimiter exists and all selected groups."
clauses = ["re.tokiter.cnstr", "re.tokiter.comp", "re.tokiter.incr"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;

int main() {
  const char *s = "a,,b,";
  regex sep("(,)");
  using Iter = cregex_token_iterator;
  Iter first(s, s + 5, sep, -1), last;
  if (*first++ != "a" || *first++ != "" || *first++ != "b" || first != last)
    return 1;
  Iter lone(s, s + 1, sep, {-1, 0});
  if (lone == last || !lone->matched || *lone++ != "a" || lone != last)
    return 2;
  Iter empty(s, s, sep, -1);
  if (empty == last || !empty->matched || empty->length() != 0 ||
      ++empty != last)
    return 3;
  int indexes[] = {1, -1};
  Iter x(s, s + 5, sep, indexes), y(s, s + 5, sep, vector<int>{1, -1});
  if (x != y || *x++ != "," || *x != "a" || x == y || ++y != x)
    return 4;
  return 42;
}
