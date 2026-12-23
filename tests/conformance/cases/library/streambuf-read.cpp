/* cf-test
purpose = "Exercise lookahead, extraction, putback and read past the last character."
clauses = ["streambuf.pub.get","streambuf.pub.pback"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct Source : std::streambuf {
  char mem[5] = "abcd";
  Source() { setg(mem, mem, mem + 4); }
};
int main() {
  Source b;
  if (b.in_avail() != 4 || b.sgetc() != 'a' || b.snextc() != 'b' ||
      b.sbumpc() != 'b')
    return 1;
  if (b.sputbackc('b') != 'b' ||
      b.sputbackc('z') != Source::traits_type::eof() || b.sungetc() != 'a')
    return 2;
  char out[7]{};
  return b.sgetn(out, 7) == 4 && out[3] == 'd' &&
                 b.snextc() == Source::traits_type::eof() && b.in_avail() == 0
             ? 42
             : 3;
}
