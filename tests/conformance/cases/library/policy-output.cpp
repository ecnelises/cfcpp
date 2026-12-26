/* cf-test
purpose = "Return the correct input positions and respect short or empty outputs in parallel range copies."
clauses = ["algorithms.parallel.overloads", "alg.copy", "alg.move", "alg.reverse", "alg.rotate", "alg.unique"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_parallel_algorithm = 202506}
*/
#include <algorithm>
#include <execution>
#include <type_traits>

namespace r = std::ranges;
struct MoveOnly {
  int value;
  MoveOnly() = default;
  MoveOnly &operator=(MoveOnly &&source) {
    value = std::exchange(source.value, 0);
    return *this;
  }
};
int main() {
  auto p = std::execution::par;
  int a[]{1, 1, 3, 3, 5};
  int b[]{0, 0, 99};
  int c[]{0, 0};
  auto x = r::copy(p, a, c);
  if (x.in != a + 2 || x.out != c + 2 || c[1] != 1)
    return 1;
  auto y = r::copy_n(p, a, 5, b, b + 2);
  if (y.in != a + 2 || y.out != b + 2 || b[2] != 99)
    return 2;
  auto none = r::copy_n(p, a, -2, b, b + 2);
  if (none.in != a || none.out != b)
    return 3;
  auto filter = [](int n) { return n > 2; };
  auto z = r::copy_if(p, a, a + 5, b, b, filter);
  if (z.in != a + 2 || z.out != b)
    return 4;
  auto unique = r::unique_copy(p, a, c);
  if (unique.in != a + 4 || unique.out != c + 2 || c[1] != 3)
    return 5;
  auto rev = r::reverse_copy(p, a, c);
  static_assert(std::is_same_v<decltype(rev),
                               r::reverse_copy_truncated_result<int *, int *>>);
  if (rev.in1 != a + 5 || rev.in2 != a + 3 || c[0] != 5 || c[1] != 3)
    return 6;
  auto right = r::rotate_copy(p, a, a + 1, c);
  if (right.in1 != a + 3 || right.in2 != a || right.out != c + 2)
    return 7;
  auto both = r::rotate_copy(p, a, a + 4, a + 5, b, b + 2);
  if (both.in1 != a + 5 || both.in2 != a + 1 || b[0] != 5 || b[1] != 1 ||
      b[2] != 99)
    return 8;
  MoveOnly input[2]{}, output[1]{};
  input[0].value = 42;
  input[1].value = 7;
  auto moved = r::move(p, input, output);
  if (moved.in != input + 1 || moved.out != output + 1 || input[0].value != 0 ||
      input[1].value != 7)
    return 9;
  return output[0].value;
}
