/* cf-test
purpose = "Free erasure functions return removal counts and keep the surviving sequence."
clauses = ["string.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string a = "abc";
  auto n = std::erase(a, 'b');
  auto m = std::erase_if(a, [](char c) { return c < 'b'; });
  return a == "c" && n == 1 && m == 1 ? 42 : 1;
}
