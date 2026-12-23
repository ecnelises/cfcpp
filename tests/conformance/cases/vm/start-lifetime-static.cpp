/* cf-test
purpose = "Trap a read of a never-started array element after reloading a constant image."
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
constexpr U value = [] {
  U u;
  std::start_lifetime(u.arr);
  u.arr[1] = 42;
  return u;
}();
int main() { return value.arr[0]; } // cf-fail
