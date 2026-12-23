/* cf-test
purpose = "Perform no extraction when bitset has size zero."
clauses = ["bitset.operators"]
mode = "run"
result = 42
hosted = true
*/
#include <locale>
#include <ios>
#include <iterator>
#include <streambuf>
#include <string>
struct Source : std::streambuf {
  explicit Source(char *s) {
    setg(s, s, s + std::char_traits<char>::length(s));
  }
};
#include <istream>
#include <iomanip>
#include <bitset>
int main() {
  char data[] = "2";
  Source b(data);
  std::istream s(&b);
  std::bitset<0> bits;
  s >> bits;
  return s.good() && s.get() == '2' ? 42 : 1;
}
