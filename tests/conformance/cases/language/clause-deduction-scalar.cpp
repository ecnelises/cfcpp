/* cf-test
purpose = "Deduce the element type from an integer between two braced clauses."
clauses = ["dcl.type.auto.deduct", "temp.deduct.call"]
mode = "run"
result = 42
*/
#include <initializer_list>
int main() {
  auto items = {{10}, 11, {21}};
  int sum = 0;
  for (int i : items)
    sum += i;
  return sum;
}
