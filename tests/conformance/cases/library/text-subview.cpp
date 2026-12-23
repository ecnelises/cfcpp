/* cf-test
purpose = "Form a non-owning string subview after a positional C string append."
clauses = ["string.substr","string.append"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <string>
int main() {
  std::string s = "abc";
  s.append("def", 1, 2);
  auto v = s.subview(1, 3);
  return v == "bce" && v.data() == s.data() + 1 ? 42 : 1;
}
