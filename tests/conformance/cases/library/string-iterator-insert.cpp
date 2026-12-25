/* cf-test
purpose = "Iterator insertion returns the first inserted character after relocation."
clauses = ["string.iterators", "string.insert"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abc";
  auto i = s.insert(s.begin() + 1, 96, 'z');
  return *i == 'z' && i == s.cbegin() + 1 && s.size() == 99 ? 42 : 1;
}
