/* cf-test
purpose = "Compare and subtract const iterators and underlying pointers"
clauses = ["const.iterators.ops"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
int main() {
  int a[] = {41, 1};
  auto i = std::make_const_iterator(a);
  int *first = a;
  const int *end = a + 2;
  return i == first && first == i && i < end && end > i && i <= end &&
                 end >= i && end - i == 2 && i - end == -2
             ? *i + i[1]
             : 0;
}
