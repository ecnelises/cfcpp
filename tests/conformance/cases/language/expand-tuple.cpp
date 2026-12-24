/* cf-test
purpose = "Use tuple access for a heterogeneous object"
clauses = ["stmt.expand", "dcl.struct.bind"]
mode = "run"
result = 42
years = [26]
*/
#include <tuple>
int read(std::tuple<int, char, long> data) {
  int sum = 0;
  template for (auto &x : data) { sum += x; }
  return sum;
}
int main() { return read(std::tuple<int, char, long>{20, 10, 12}); }
