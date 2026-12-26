/* cf-test
purpose = "Check each dimension even for an offset inside the storage."
clauses = ["structure.specifications", "mdspan.mdspan.members"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <mdspan>
int main() {
  int data[6]{};
  std::mdspan<int, std::extents<int, 2, 3>> m(data);
  return m[0, 3]; // cf-fail
}
