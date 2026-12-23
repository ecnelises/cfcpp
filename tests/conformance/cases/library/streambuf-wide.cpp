/* cf-test
purpose = "Store wide characters and consume them from a shared array."
clauses = ["streambuf.pub.get","streambuf.pub.put"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct W : std::wstreambuf {
  wchar_t a[4]{};
  W() { setp(a, a + 4); }
  void rewind() { setg(a, a, pptr()); }
};
int main() {
  W b;
  b.sputn(L"wide", 4);
  b.rewind();
  return b.snextc() == L'i' && b.sbumpc() == L'i' && b.sgetc() == L'd' ? 42 : 0;
}
