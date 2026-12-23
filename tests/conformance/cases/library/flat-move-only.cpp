/* cf-test
purpose = "Retain unconsumed mapped values on a duplicate key and move columns out together."
clauses = ["flat.map.modifiers", "flat.map.access", "flat.map.cons"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <memory>
using namespace std;
int main() {
  flat_map<int, unique_ptr<int>> m;
  m.try_emplace(3, make_unique<int>(20));
  auto ptr = make_unique<int>(22);
  if (m.try_emplace(3, move(ptr)).second || !ptr)
    return 1;
  m.insert(pair<int, unique_ptr<int>>{1, move(ptr)});
  auto copy = move(m);
  if (!m.empty() || copy.size() != 2 || ptr)
    return 2;
  auto cols = move(copy).extract();
  if (!copy.empty() || cols.keys.size() != 2 || cols.keys[0] != 1)
    return 3;
  m.replace(move(cols.keys), move(cols.values));
  return *m[1] + *m.at(3);
}
