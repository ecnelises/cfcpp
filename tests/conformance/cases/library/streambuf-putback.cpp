/* cf-test
purpose = "Dispatch a failed putback with or without an explicit replacement character."
clauses = ["streambuf.virt.pback","streambuf.pub.pback"]
mode = "run"
result = 42
hosted = true
*/
#include <streambuf>
#include <locale>
struct B : std::streambuf {
  int calls = 0;
  int_type pbackfail(int_type n) override {
    ++calls;
    return traits_type::not_eof(n);
  }
};
int main() {
  B b;
  return b.sputbackc('a') == 'a' && b.sungetc() != B::traits_type::eof() &&
                 b.calls == 2
             ? 42
             : 1;
}
