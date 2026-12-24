/* cf-test
purpose = "Empty and input-only buffers reject unavailable sequences and extreme offsets."
clauses = ["depr.strstreambuf.cons", "depr.strstreambuf.virtuals"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

#include <limits>
int main() {
  using S = std::ios;
  std::strstreambuf a, b("text", 0);
  if (a.pubseekpos(0) != -1 || a.sgetc() != -1 || a.sungetc() != -1 ||
      a.pcount())
    return 1;
  if (b.pubseekoff(1, S::beg) != -1 || b.pubseekoff(0, S::beg, S::out) != -1 ||
      b.sgetc() != 't')
    return 2;
  if (b.pubseekoff(std::numeric_limits<std::streamoff>::max(), S::end, S::in) !=
          -1 ||
      b.pubseekoff(std::numeric_limits<std::streamoff>::min(), S::cur, S::in) !=
          -1)
    return 3;
  return b.pubsetbuf(nullptr, 0) == &b &&
                 b.pubseekoff(-2, S::end, S::in) == 2 && b.sbumpc() == 'x'
             ? 42
             : 4;
}
