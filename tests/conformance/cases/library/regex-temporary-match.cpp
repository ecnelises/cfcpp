/* cf-test
purpose = "Allow a temporary input when no results escape."
clauses = ["re.alg.match", "re.alg.search"]
mode = "run"
result = 42
hosted = true
*/
#include <regex>
using namespace std;

int main() {
  return regex_match(string("a"), regex("a")) &&
                 regex_search(string("bb"), regex("b"))
             ? 42
             : 1;
}
