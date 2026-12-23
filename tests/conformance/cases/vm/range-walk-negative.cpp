/* cf-test
purpose = "Reject a negative bounded displacement when the sentinel and iterator types differ"
clauses = ["range.iter.op.advance"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <iterator>
struct End {
  int *p;
  friend bool operator==(int *i, End e) { return i == e.p; }
};
int main() {
  int a[] = {1, 42};
  auto i = a + 1;
  auto e = End{a};
  std::ranges::advance(i, -1, e); // cf-fail
  return 0;
}
