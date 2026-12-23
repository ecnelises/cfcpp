/* cf-test
purpose = "Use initializer lists and overlapping reverse iterators as sources."
clauses = ["string.assign","string.append","string.op.append"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s;
  s = {'a', 'b'};
  s += {'d', 'c'};
  s.assign(s.begin(), s.end() - 1);
  s.append(s.rbegin(), s.rend());
  return s == "abddba" ? 42 : 1;
}
