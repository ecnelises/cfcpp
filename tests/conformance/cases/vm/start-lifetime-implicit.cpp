/* cf-test
purpose = "Do not silently value-initialize siblings on implicit union array activation."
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
  u.arr[1] = 42;
  return u.arr[2]; // cf-fail
}
