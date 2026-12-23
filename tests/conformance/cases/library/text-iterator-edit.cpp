/* cf-test
purpose = "Iterator list insertion and range erasure return iterators into the modified string."
clauses = ["string.insert","string.erase"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "ab";
  auto i = s.insert(s.begin() + 1, {'y', 'z'});
  if (*i != 'y')
    return 1;
  i = s.erase(i, s.end() - 1);
  return *i == 'b' && s == "ab" ? 42 : 2;
}
