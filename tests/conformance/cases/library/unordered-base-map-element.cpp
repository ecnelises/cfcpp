/* cf-test
purpose = "Update a mapped value by subscript and read it by checked access."
clauses = ["unord.map.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <unordered_map>
int main() {
  std::unordered_map<int, int> m;
  m[1] = 42;
  return m.at(1);
}
