/* cf-test
purpose = "A successful insertion precedes an exception while advancing the source buffer."
clauses = ["istream.unformatted","istream.extractors"]
mode = "run"
result = 42
hosted = true
*/
#include <sstream>
struct Source : std::streambuf {
  int_type underflow() override { return 'x'; }
  int_type uflow() override { throw 1; }
};
int main() {
  Source src;
  std::istream in(&src);
  std::stringbuf out;
  in.get(out, '!');
  if (in.fail() || out.str() != "x") return 1;
  in >> &out;
  return !in.fail() && out.str() == "xx" ? 42 : 2;
}
