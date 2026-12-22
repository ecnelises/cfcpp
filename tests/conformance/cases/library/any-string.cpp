/* cf-test
purpose = "The contained string is deep-copied and is mutable through the matching reference"
clauses = ["any.cons","any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
#include <string>
int main() {
  std::any a = std::string("hello");
  std::any b = a;
  std::any_cast<std::string &>(a) = "world";
  return std::any_cast<std::string>(b) == "hello" ? 42 : 0;
}
