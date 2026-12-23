/* cf-test
purpose = "Search both directions for strings, individual characters and sets."
clauses = ["string.find"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abba";
  return s.rfind("bb") == 1 && s.find_last_of("ab") == 3 &&
                 s.find_first_not_of('a') == 1 &&
                 s.find_last_not_of("a") == 2 && s.find_first_of("bb") == 1 &&
                 s.find(std::string_view("bb")) == 1
             ? 42
             : 1;
}
