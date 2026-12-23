/* cf-test
purpose = "Deduce adaptor types directly from the container and insertion position"
clauses = ["insert.iterator","back.insert.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>
int main() {
  std::vector<int> v;
  std::back_insert_iterator append(v);
  *append = 1;
  std::insert_iterator i(v, v.begin());
  *i = 41;
  return v[0] + v[1];
}
