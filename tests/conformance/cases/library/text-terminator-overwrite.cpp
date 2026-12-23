/* cf-test
purpose = "Supply the entire requested output range to the user operation."
clauses = ["string.capacity"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <string>
int main() {
  std::string s = "ab";
  s.reserve(20);
  s.resize_and_overwrite(5, [](char *p, std::size_t n) {
    for (int i = 2; i < 5; ++i)
      p[i] = 'c';
    return n;
  });
  return s == "abccc" ? 42 : 1;
}
