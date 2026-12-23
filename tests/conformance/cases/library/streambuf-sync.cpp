/* cf-test
purpose = "Dispatch synchronization and installation of external storage."
clauses = ["streambuf.virt.buffer"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  int total = 0;
  int sync() override { return ++total; }
  std::streambuf *setbuf(char *s, std::streamsize n) override {
    setp(s, s + n);
    return this;
  }
};
int main() {
  B b;
  char s[3]{};
  return b.pubsetbuf(s, 3) == &b && b.sputn("ABC", 3) == 3 &&
                 b.pubsync() == 1 && s[2] == 'C'
             ? 42
             : 0;
}
