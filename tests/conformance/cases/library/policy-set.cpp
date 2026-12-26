/* cf-test
purpose = "Preserve multiplicity and return resumable input iterators for bounded parallel set algorithms."
clauses = ["algorithms.parallel.overloads", "alg.merge", "set.union", "set.intersection", "set.difference", "set.symmetric.difference"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <execution>
#include <type_traits>

namespace r = std::ranges;
struct Item {
  int key, id;
};

int main() {
  auto p = std::execution::par;
  Item l[]{{1, 1}, {2, 7}}, h[]{{1, 5}, {1, 6}};
  Item dest[2]{};
  auto m = r::merge(p, l, h, dest, {}, &Item::key, &Item::key);
  if (m.in1 != l + 1 || m.in2 != h + 1 || m.out != dest + 2 ||
      dest[0].id != 1 || dest[1].id != 5)
    return 1;
  int a[]{1, 1, 2, 3, 6, 6, 8}, b[]{1, 1, 1, 3, 4, 6, 7};
  int buf[]{0, 0, 0, 99};
  auto u = r::set_union(p, a, a + 7, b, b + 7, buf, buf + 3);
  if (u.in1 != a + 2 || u.in2 != b + 3 || u.out != buf + 3 || buf[2] != 1)
    return 2;
  auto i = r::set_intersection(p, a, a + 7, b, b + 7, buf, buf + 2);
  if (i.in1 != a + 3 || i.in2 != b + 3 || i.out != buf + 2)
    return 3;
  auto j = r::set_intersection(p, i.in1, a + 7, i.in2, b + 7, buf, buf + 3);
  if (j.in1 != a + 7 || j.in2 != b + 7 || j.out != buf + 2 || buf[0] != 3 ||
      buf[1] != 6)
    return 4;
  auto d = r::set_difference(p, a, a + 7, b, b + 7, buf, buf);
  static_assert(
      std::is_same_v<decltype(d),
                     r::set_difference_truncated_result<int *, int *, int *>>);
  if (d.in1 != a + 2 || d.in2 != b + 3 || d.out != buf)
    return 5;
  auto e = r::set_difference(p, d.in1, a + 7, d.in2, b + 7, buf, buf + 1);
  if (e.in1 != a + 5 || e.in2 != b + 6 || e.out != buf + 1 || buf[0] != 2)
    return 6;
  auto f = r::set_difference(p, a, a + 2, b, b + 7, buf, buf + 2);
  if (f.in1 != a + 2 || f.in2 != b + 2 || f.out != buf)
    return 7;
  auto g = r::set_symmetric_difference(p, a, a + 7, b, b + 7, buf, buf + 2);
  if (g.in1 != a + 4 || g.in2 != b + 4 || g.out != buf + 2 || buf[0] != 1 ||
      buf[1] != 2)
    return 8;
  int rest[4]{};
  auto k = r::set_symmetric_difference(p, g.in1, a + 7, g.in2, b + 7, rest,
                                       rest + 4);
  if (k.in1 != a + 7 || k.in2 != b + 7 || k.out != rest + 4 || buf[3] != 99)
    return 9;
  return rest[0] + rest[1] + rest[2] + rest[3] + 17;
}
