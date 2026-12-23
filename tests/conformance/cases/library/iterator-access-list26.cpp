/* cf-test
purpose = "C++26 initializer list data and empty reflect the stored range"
clauses = ["support.initlist.access"]
mode = "run"
result = 42
hosted = false
years = [26]
*/
#include <iterator>
int main() {
  std::initializer_list<int> x{42};
  return !x.empty() && x.data() == x.begin() ? *x.data() : 0;
}
