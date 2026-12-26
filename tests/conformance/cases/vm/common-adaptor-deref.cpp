/* cf-test
purpose = "Reject dereference of the sentinel alternative"
clauses = ["common.iter.access"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
cxx26 = {mode = "vm-policy", code = "E.vm.contract"}
*/
#include <iterator>
struct End {
  int *p;
  friend constexpr bool operator==(const int *i, End e) { return i == e.p; }
  friend constexpr std::ptrdiff_t operator-(End e, const int *i) {
    return e.p - i;
  }
  friend constexpr std::ptrdiff_t operator-(const int *i, End e) {
    return i - e.p;
  }
};
using C = std::common_iterator<int *, End>;
int main() {
  int a[1] = {};
  C e(End{a + 1});
  return *e; // cf-fail
}
