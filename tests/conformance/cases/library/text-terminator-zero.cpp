/* cf-test
purpose = "The size subscript may be assigned the value char()."
clauses = ["string.access"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string a = "hey";
  a[a.size()] = char();
  return a == "hey" ? 42 : 1;
}
