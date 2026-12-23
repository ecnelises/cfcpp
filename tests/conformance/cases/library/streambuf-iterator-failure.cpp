/* cf-test
purpose = "Stop writing to a stream buffer once its iterator experiences failure."
clauses = ["ostreambuf.iter.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <streambuf>
struct B : std::streambuf {
  int calls = 0;
  int_type overflow(int_type) override {
    ++calls;
    return traits_type::eof();
  }
};
int main() {
  B b;
  std::ostreambuf_iterator<char> o(&b);
  *o++ = 'a';
  *o++ = 'b';
  return o.failed() && b.calls == 1 ? 42 : 0;
}
