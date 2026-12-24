/* cf-test
purpose = "Custom storage is replaced only after a successful allocation."
clauses = ["depr.strstreambuf.cons", "depr.strstreambuf.virtuals", "depr.strstreambuf.members"]
mode = "run"
result = 42
years = [20, 23]
hosted = true
*/
#include <strstream>

int allocs, frees;
bool fail;
bool throwing;
std::size_t size;
void *allocate(std::size_t n) {
  if (throwing)
    throw std::bad_alloc();
  if (fail)
    return nullptr;
  ++allocs;
  size = n;
  return new char[n];
}
void release(void *p) {
  ++frees;
  delete[] static_cast<char *>(p);
}
int main() {
  {
    std::strstreambuf b(allocate, release);
    throwing = true;
    if (b.sputc('a') != -1 || b.pcount())
      return 6;
    throwing = false;
    fail = true;
    if (b.sputc('a') != -1 || b.pcount() != 0)
      return 1;
    fail = false;
    b.sputc('a');
    std::size_t n = size;
    for (std::size_t i = 1; i < n; ++i)
      b.sputc('x');
    char *start = b.str();
    if (b.sputc('b') != -1 || allocs != 1)
      return 2;
    b.freeze(false);
    fail = true;
    if (b.sputc('b') != -1 || frees || b.str() != start)
      return 3;
    b.freeze(false);
    fail = false;
    if (b.sputc('b') != 'b' || b.sbumpc() != 'a' || frees != 1 || allocs != 2 ||
        size <= n)
      return 4;
  }
  return allocs == frees ? 42 : 5;
}
