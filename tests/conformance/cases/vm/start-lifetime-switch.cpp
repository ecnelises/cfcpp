/* cf-test
purpose = "Invalidate the previous member after explicitly activating another member."
clauses = ["basic.memobj","obj.lifetime"]
mode = "vm-ub"
code = "E.vm.ub.union"
years = [26]
*/
#include <memory>
#include <new>
#include <type_traits>
union U {
  int x;
  int arr[4];
};
int main() {
  U u{42};
  std::start_lifetime(u.arr);
  u.arr[0] = 2;
  return u.x; // cf-fail
}
