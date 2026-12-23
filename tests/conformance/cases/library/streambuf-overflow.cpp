/* cf-test
purpose = "Stop a bulk insertion on a failed overflow after a partial write."
clauses = ["streambuf.virt.put"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  int total = 0;
  int_type overflow(int_type c) override {
    if (c == '!')
      return traits_type::eof();
    total += c - '0';
    return c;
  }
};
int main() {
  B b;
  return b.sputn("987666!1", 8) == 6 && b.total == 42 ? 42 : 0;
}
