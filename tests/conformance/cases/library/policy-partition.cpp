/* cf-test
purpose = "Stop a parallel partition copy when the next selected output has no room and resume with its unconsumed input."
clauses = ["algorithms.parallel.overloads", "alg.partitions"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <execution>

struct Value {
  int n;
};
int main() {
  auto p = std::execution::seq;
  auto odd = [](int v) { return v % 2 != 0; };
  Value a[]{{2}, {3}, {4}, {6}, {7}, {8}};
  Value yes[1]{}, no[4]{};
  auto x = std::ranges::partition_copy(p, a, yes, no, odd, &Value::n);
  if (x.in != a + 4 || x.out1 != yes + 1 || x.out2 != no + 3 || yes[0].n != 3 ||
      no[2].n != 6)
    return 1;
  auto y = std::ranges::partition_copy(p, x.in, a + 6, yes, yes + 1, no, no,
                                       odd, &Value::n);
  if (y.in != a + 5 || y.out1 != yes + 1 || y.out2 != no || yes[0].n != 7)
    return 2;
  auto z = std::ranges::partition_copy(p, y.in, a + 6, yes, yes, no, no + 1,
                                       odd, &Value::n);
  return z.in == a + 6 && z.out1 == yes && z.out2 == no + 1 ? no[0].n + 34 : 3;
}
