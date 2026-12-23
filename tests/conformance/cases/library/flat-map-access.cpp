/* cf-test
purpose = "Update through subscripts and assignment and throw for missing checked keys."
clauses = ["flat.map.access", "flat.map.modifiers", "flat.map.capacity"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <stdexcept>
using namespace std;
int main() {
  flat_map<int, int> m{{2, 9}, {7, 12}};
  m[5] += 8;
  if (m.insert_or_assign(5, 20).second || m[5] != 20)
    return 1;
  int key = 2;
  auto p = m.insert_or_assign(m.end(), key, 22);
  const auto &c = m;
  if (p != m.begin() || c.at(key) != 22 || c.size() != 3 || c.max_size() < 3)
    return 2;
  try {
    (void)c.at(4);
    return 3;
  } catch (const out_of_range &) {
  }
  try {
    (void)m.at(3);
    return 4;
  } catch (const out_of_range &) {
  }
  return c.at(5) + c.at(2);
}
