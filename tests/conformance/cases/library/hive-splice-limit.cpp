/* cf-test
purpose = "Leave both hives unchanged when some incoming active block is too large."
clauses = ["hive.operations", "hive.capacity"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <stdexcept>
using namespace std;
int main() {
  hive<int> a(hive_limits{2, 2}), b(hive_limits{2, 4});
  a.insert(20);
  b.reserve(6);
  b.insert({1, 2, 22});
  auto p = a.begin(), q = b.begin();
  auto ca = a.capacity(), cb = b.capacity();
  try {
    a.splice(b);
    return 1;
  } catch (const length_error &) {
  }
  if (a.size() != 1 || b.size() != 3 || a.capacity() != ca ||
      b.capacity() != cb || a.begin() != p || b.begin() != q)
    return 2;
  b.erase(--b.end());
  a.splice(b);
  if (!b.empty() || b.capacity() != 4 || a.size() != 3)
    return 3;
  return 20 + *p + *next(q);
}
