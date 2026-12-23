/* cf-test
purpose = "Use output positioning for both offsets and absolute positions."
clauses = ["ostream.seeks"]
mode = "run"
result = 42
hosted = true
*/
#include <ostream>
#include <string>
struct B : std::streambuf {
  char data[120]{};
  B() { setp(data, data + 119); }
};
#include <iomanip>
#include <bitset>
#include <iterator>
#include <string_view>
#include <locale>
struct Buf : std::streambuf {
  off_type n = 0;
  pos_type seekoff(off_type x, std::ios_base::seekdir way,
                   std::ios_base::openmode m) override {
    if (m != std::ios_base::out)
      return pos_type(-1);
    if (way == std::ios_base::cur)
      n += x;
    else
      n = x;
    return pos_type(n);
  }
  pos_type seekpos(pos_type p, std::ios_base::openmode m) override {
    n = p;
    return p;
  }
};
int main() {
  Buf b;
  std::ostream os(&b);
  os.seekp(std::streampos(40)).seekp(2, std::ios_base::cur);
  return os.tellp() == std::streampos(42) ? 42 : 1;
}
