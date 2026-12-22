/* cf-test
purpose = "The position of the terminator is valid for indexing and out of range for at."
clauses = ["string.access"]
mode = "run"
result = 42
hosted = true
*/
#include <string>
#include <stdexcept>
int main() {
  const std::string s="a";
  if (s[1]!=0) return 1;
  try { s.at(1); return 2; }
  catch(const std::out_of_range&) { return 42; }
}
