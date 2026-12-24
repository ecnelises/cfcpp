/* cf-test
purpose = "Both signed and unsigned character arrays preserve all byte values."
clauses = ["depr.strstreambuf.cons", "depr.strstreambuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int main() {
  signed char s[3] = {-1, -128, 0};
  const unsigned char t[2] = {255, 128};
  std::strstreambuf a(s, 0), b(t, 2);
  if (a.sbumpc() != 255 || a.sgetc() != 128 || b.sgetc() != 255 ||
      b.snextc() != 128)
    return 1;
  const signed char *cs = s;
  unsigned char u[3] = {};
  std::strstreambuf c(cs, 0), d(u, 3, u);
  if (c.sbumpc() != 255 || c.sputbackc('x') != -1)
    return 2;
  return d.sputc(static_cast<char>(255)) == 255 && u[0] == 255 &&
                 d.sbumpc() == 255
             ? 42
             : 3;
}
