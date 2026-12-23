/* cf-test
purpose = "Detect the first failed output through either increment form."
clauses = ["ostreambuf.iter.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <streambuf>
struct B : std::streambuf {
  char text[3]{};
  B() { setp(text, text + 2); }
};
int main() {
  B b;
  std::ostreambuf_iterator<char> o(&b);
  *o++ = 'a';
  *++o = 'b';
  if (o.failed())
    return 1;
  *o = 'c';
  return o.failed() && b.text[1] == 'b' ? 42 : 2;
}
