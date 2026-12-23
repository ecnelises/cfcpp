/* cf-test
purpose = "A counted insertion can read across the insertion point in its own original sequence."
clauses = ["string.insert"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string s = "abcd";
  s.insert(1, s.data(), 4);
  return s == "aabcdbcd" ? 42 : 1;
}
