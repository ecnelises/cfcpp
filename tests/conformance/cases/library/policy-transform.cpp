/* cf-test
purpose = "Bound unary and binary transforms, replacement and filtering while applying input projections."
clauses = ["algorithms.parallel.overloads", "alg.transform", "alg.replace", "alg.remove"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <execution>
namespace r = std::ranges;
struct Row {
  int key;
};
int main() {
  auto p = std::execution::par_unseq;
  Row a[]{{1}, {2}, {3}, {4}};
  Row b[]{{39}, {40}, {41}};
  int out[2]{};
  auto plus = [](int x, int y) { return x + y; };
  auto even = [](int n) { return n % 2 == 0; };
  auto x = r::transform(p, a, out, [](int n) { return n + 40; }, &Row::key);
  if (x.in != a + 2 || x.out != out + 2 || out[1] != 42)
    return 1;
  auto y = r::transform(p, a, b, out, plus, &Row::key, &Row::key);
  if (y.in1 != a + 2 || y.in2 != b + 2 || y.out != out + 2 || out[0] != 40 ||
      out[1] != 42)
    return 2;
  Row dest[2]{};
  auto z = r::replace_copy(p, a, dest, {2}, {42}, &Row::key);
  if (z.in != a + 2 || dest[0].key != 1 || dest[1].key != 42)
    return 3;
  auto f = r::replace_copy_if(p, a, dest, even, {40}, &Row::key);
  if (f.out != dest + 2 || dest[1].key != 40)
    return 4;
  auto g = r::remove_copy(p, a, dest, {2}, &Row::key);
  if (g.in != a + 3 || dest[0].key != 1 || dest[1].key != 3)
    return 5;
  auto h = r::remove_copy_if(p, a, dest, even, &Row::key);
  if (h.in != a + 4 || h.out != dest + 2)
    return 6;
  return out[1];
}
