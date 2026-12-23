/* cf-test
purpose = "Compare stream buffer iterators by end status, independent of the underlying buffer."
clauses = ["istreambuf.iterator.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <streambuf>
struct B : std::streambuf {
  char text[2] = "A";
  B() { setg(text, text, text + 1); }
};
int main() {
  B a, b;
  std::istreambuf_iterator<char> i(&a), j(&b);
  if (i != j)
    return 1;
  ++i;
  if (i == j)
    return 2;
  ++j;
  return i.equal(j) ? 42 : 3;
}
