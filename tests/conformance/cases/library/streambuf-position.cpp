/* cf-test
purpose = "Dispatch absolute and relative positioning with the requested open mode."
clauses = ["streambuf.buffer","streambuf.virt.buffer"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  pos_type seekoff(off_type n, std::ios::seekdir way,
                   std::ios::openmode m) override {
    return pos_type(n + (way == std::ios::beg ? 10 : 0) +
                    (m == std::ios::out ? 20 : 0));
  }
  pos_type seekpos(pos_type p, std::ios::openmode m) override {
    return p + off_type(1);
  }
};
int main() {
  B b;
  return b.pubseekoff(12, std::ios::beg, std::ios::out) == std::streampos(42) &&
                 b.pubseekpos(std::streampos(41)) == std::streampos(42)
             ? 42
             : 1;
}
