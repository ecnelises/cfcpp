/* cf-test
purpose = "Throw out_of_range without inserting an absent key."
clauses = ["map.access"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <stdexcept>
int main() {
  std::map<int, int> m;
  try {
    return m.at(1);
  } catch (const std::out_of_range &) {
    return m.empty() ? 42 : 1;
  }
}
