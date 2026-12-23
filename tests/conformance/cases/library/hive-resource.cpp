/* cf-test
purpose = "Move elements into different polymorphic resources and preserve destination limits on assignment."
clauses = ["hive.cons", "hive.syn", "hive.capacity"]
mode = "run"
result = 42
years = [26]
hosted = true
*/
#include <hive>
#include <memory_resource>
using namespace std;
int main() {
  pmr::monotonic_buffer_resource r, q;
  pmr::hive<int> m({1, 2, 3, 4}, hive_limits(2, 2), &r);
  int *p = &*m.rbegin();
  if (m.get_iterator(p) != prev(m.end()))
    return 1;
  pmr::hive<int> n(move(m), &q);
  if (n.get_allocator().resource() != &q || !m.empty())
    return 2;
  pmr::hive<int> o(hive_limits(1, 5), &r);
  o = move(n);
  if (o.block_capacity_limits().max != 5 || !n.empty())
    return 3;
  o.insert(32);
  o.sort();
  int s = 0;
  for (auto x : o)
    s += x;
  return s;
}
