/* cf-test
purpose = "A failed lookahead at EOF preserves the position of a byte subsequently put back, including after block input."
clauses = ["filebuf.virtuals", "streambuf.pub.pback", "istream.unformatted"]
mode = "run"
result = 42
hosted = true
*/
#include <fstream>
int main() {
  {
    std::ofstream out("file", std::ios::binary);
    out << "a*";
  }
  for (int bulk = 0; bulk < 2; ++bulk) {
    std::ifstream in("file", std::ios::binary);
    if (bulk) {
      char bytes[2];
      if (!in.read(bytes, 2) || bytes[1] != '*')
        return 1;
    } else if (in.get() != 'a' || in.get() != '*')
      return 2;
    if (in.peek() != std::char_traits<char>::eof() || !in.eof())
      return 3;
    in.unget();
    if (!in || in.tellg() != std::streampos(1) || in.peek() != '*')
      return 4;
    in.seekg(0, std::ios::cur);
    if (in.get() != '*')
      return 5;
  }
  return 42;
}
