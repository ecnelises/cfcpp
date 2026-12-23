/* cf-test
purpose = "Rethrow the original buffer exception through the badbit mask."
clauses = ["istream.unformatted"]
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
struct Input : std::streambuf {
  int_type underflow() override { throw 42; }
};
int main() {
  Input b;
  std::istream s(&b);
  s.exceptions(s.badbit);
  try {
    s.peek();
  } catch (int e) {
    return s.bad() ? e : 0;
  }
  return 1;
}
