/* cf-test
purpose = "Remove the deprecated zero argument overload of reserve."
clauses = ["string.capacity"]
mode = "diagnose"
code = "E.overload.none"
years = [26]
*/
#include <string>
int main() {
  std::string s = "a";
  s.reserve(); // cf-fail
}
