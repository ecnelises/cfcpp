/* cf-test
purpose = "Preserve the old input value across iterator postincrement."
clauses = ["istream.iterator.ops"]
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
  char data[] = " 1 2 39";
  Source b(data);
  std::istream s(&b);
  std::istream_iterator<int> p(s);
  int sum = 0;
  while (p != std::default_sentinel)
    sum += *p++;
  return sum;
}
