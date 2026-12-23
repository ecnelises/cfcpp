/* cf-test
purpose = "Check initial areas and the default virtual buffer operations."
clauses = ["streambuf.cons","streambuf.virt.buffer","streambuf.virt.get","streambuf.virt.put"]
mode = "run"
result = 42
hosted = true
*/
#include <ios>
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  bool empty() {
    return eback() == nullptr && gptr() == nullptr && egptr() == nullptr &&
           pbase() == nullptr && pptr() == nullptr && epptr() == nullptr;
  }
};
int main() {
  B b;
  if (!b.empty() || b.in_avail() != 0 || b.pubsync() != 0 ||
      b.pubsetbuf(nullptr, 0) != &b)
    return 1;
  if (b.sputc('x') != B::traits_type::eof() ||
      b.sgetc() != B::traits_type::eof() ||
      b.sungetc() != B::traits_type::eof())
    return 2;
  return b.pubseekoff(0, std::ios::cur) == std::streampos(-1) &&
                 b.pubseekpos(std::streampos(1)) == std::streampos(-1)
             ? 42
             : 3;
}
