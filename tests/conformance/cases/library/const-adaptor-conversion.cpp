/* cf-test
purpose = "Convert const iterator lvalues and rvalues to compatible constant pointer types"
clauses = ["const.iterators.ops","temp.deduct.conv"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <iterator>
int main() {
  int n = 42;
  auto i = std::make_const_iterator(&n);
  const int *p = i;
  const int *q = std::move(i);
  return p == q ? *p : 0;
}
