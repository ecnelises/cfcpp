/* cf-test
purpose = "Extract an integer from a string_view suffix."
clauses = ["istringstream.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
#include <string_view>
int main() {
  std::string_view v = "abc42!";
  std::istringstream s(v.substr(3));
  int n = 0;
  s >> n;
  return s.get() == '!' ? n : 1;
}
