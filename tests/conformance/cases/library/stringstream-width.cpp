/* cf-test
purpose = "Limit the number of extracted characters with setw."
clauses = ["istringstream.members","string.io"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
#include <string>
#include <utility>
#include <limits>
#include <iomanip>
int main() {
  std::istringstream s("xyz");
  std::string a;
  s >> std::setw(2) >> a;
  return a == "xy" && s.get() == 'z' ? 42 : 0;
}
