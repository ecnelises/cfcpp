/* cf-test
purpose = "Check source extents before converting a multidimensional mapping."
clauses = ["structure.specifications", "mdspan.mdspan.cons"]
mode = "vm-policy"
code = "E.vm.contract"
years = [26]
*/
#include <mdspan>
int main() {
  int data[6]{};
  std::mdspan<int, std::dextents<int, 2>> src(data, 2, 3);
  std::mdspan<int, std::extents<int, 3, 2>> dst(src); // cf-fail
}
