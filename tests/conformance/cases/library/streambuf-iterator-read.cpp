/* cf-test
purpose = "Retain the prior character through the post-increment proxy and compare with the sentinel."
clauses = ["istreambuf.iterator.ops","istreambuf.iterator.proxy"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <streambuf>
struct B : std::streambuf {
  char text[4] = "abc";
  B() { setg(text, text, text + 3); }
};
int main() {
  B b;
  std::istreambuf_iterator<char> it(&b), stop;
  if (*it != 'a' || *it++ != 'a' || *it != 'b' || it == stop)
    return 1;
  auto old = it++;
  if (*old != 'b' || *it != 'c')
    return 2;
  ++it;
  return it == stop && std::default_sentinel == it ? 42 : 0;
}
