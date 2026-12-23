/* cf-test
purpose = "Construct from a character list and an iterator pair."
clauses = ["string.cons","string.iterators"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
int main() {
  std::string a{'a', 'b'};
  std::string b(a.begin(), a.end());
  return b == "ab" ? 42 : 2;
}
