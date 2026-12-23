/* cf-test
purpose = "Stop before the first nonbinary digit of a bitset."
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
  char data[] = " 101010!";
  Source b(data);
  std::istream s(&b);
  std::bitset<9> bits;
  s >> bits;
  return s.get() == '!' ? bits.to_ulong() : 0;
}
