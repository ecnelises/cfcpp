/* cf-test
purpose = "Compare the input alphabet through the supplied traits."
clauses = ["bitset.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <bitset>
struct Case : std::char_traits<char> {
  static constexpr bool eq(char a, char b) {
    return a == b || (a == 'A' && b == 'a') || (a == 'a' && b == 'A');
  }
};
int main() {
  std::basic_string<char, Case> s = "A1a1";
  std::bitset<4> b(s, 0, 4, 'a', '1');
  return b.to_ulong() == 5 ? 42 : 1;
}
