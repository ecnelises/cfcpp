/* cf-test
purpose = "Pass a polymorphic allocator to both sequences across copy, move, sorted and range construction."
clauses = ["flat.map.cons", "flat.set.cons", "flat.multimap.cons", "flat.multiset.cons"]
mode = "run"
result = 42
years = [23, 26]
hosted = true
*/
#include <flat_map>
#include <flat_set>
#include <memory_resource>
using namespace std;
using M = flat_map<int, long, less<int>, pmr::vector<int>, pmr::vector<long>>;
using S = flat_multiset<int, less<int>, pmr::vector<int>>;
using A = pmr::polymorphic_allocator<byte>;
static_assert(uses_allocator_v<M, A> && uses_allocator_v<S, A>);
static_assert(!uses_allocator_v<M, allocator<int>>);
int main() {
  pmr::monotonic_buffer_resource r1, r2;
  A a(&r1), b(&r2);
  M m({{3, 1}, {1, 2}}, a);
  if (m.keys().get_allocator().resource() != &r1 ||
      m.values().get_allocator().resource() != &r1)
    return 1;
  M n(m, b);
  M p(move(n), a);
  if (!n.empty() || p.keys().get_allocator().resource() != &r1 ||
      p.values().get_allocator().resource() != &r1 || p != m)
    return 2;
  S s(sorted_equivalent, {1, 2, 2, 3}, b);
  auto seq = move(s).extract();
  if (seq.get_allocator().resource() != &r2 || seq.size() != 4)
    return 3;
  pair<int, long> data[]{{2, 20}, {3, 22}};
  flat_map q(from_range, data, b);
  static_assert(is_same_v<decltype(q), M>);
  if (q.values().get_allocator().resource() != &r2 ||
      q.keys().get_allocator().resource() != &r2)
    return 4;
  return q[2] + q[3];
}
