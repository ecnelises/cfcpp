/* cf-test
purpose = "Reject assignment of nullptr to a string."
clauses = ["string.cons"]
mode = "diagnose"
code = "E.overload.deleted"
years = [23,26]
*/
#include <string>
int main() {
  std::string s = "x";
  s = nullptr; // cf-fail
}
