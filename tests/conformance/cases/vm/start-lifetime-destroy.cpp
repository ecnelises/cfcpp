/* cf-test
purpose = "Trap a read after an array element has been destroyed."
clauses = ["basic.memobj","obj.lifetime"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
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
  U u;
  std::start_lifetime(u.arr);
  std::construct_at(&u.arr[0], 42);
  std::destroy_at(&u.arr[0]);
  return u.arr[0]; // cf-fail
}
