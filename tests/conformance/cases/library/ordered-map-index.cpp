/* cf-test
purpose = "Value-initialize a missing mapped value and modify through its reference."
clauses = ["map.access"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
int main() {
  std::map<int, int> m;
  m[3] += 20;
  m[2] = 22;
  return m[3] + m[2];
}
