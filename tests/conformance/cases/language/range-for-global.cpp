/* cf-test
purpose = "Retain a static list backing array and its element addresses."
clauses = ["dcl.init.list", "class.temporary", "basic.stc.static"]
mode = "run"
result = 42
hosted = true
*/
#include <initializer_list>
constexpr auto data = {19, 23};
static_assert(*data.begin() == 19);
int main() {
  int sum = 0;
  for (int n : data)
    sum += n;
  return sum;
}
