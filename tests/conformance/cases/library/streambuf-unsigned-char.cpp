/* cf-test
purpose = "Avoid collision between a byte of all ones and the EOF indicator."
clauses = ["streambuf.pub.get","streambuf.pub.put"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  char data[2]{};
  B() { setp(data, data + 2); }
  void read() { setg(data, data, pptr()); }
};
int main() {
  B b;
  char c = static_cast<char>(255);
  if (b.sputc(c) != 255)
    return 1;
  b.read();
  return b.sbumpc() == 255 && b.sbumpc() == B::traits_type::eof() ? 42 : 2;
}
