/* cf-test
purpose = "An insertion from iterators into the same string snapshots the source characters."
clauses = ["string.iterators", "string.insert"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "zab";
  s.insert(s.cbegin() + 1, s.begin(), s.end());
  return s == "zzabab" ? 42 : 1;
}
