/* cf-test
purpose = "Respect zero, negative and narrow positive counts, including the result iterator."
clauses = ["alg.copy", "alg.fill"]
hosted = true
mode = "run"
result = 42
*/
#include <algorithm>
constexpr int check() {
  int in[] = {19, 23, 5};
  int out[3] = {};
  if (std::fill_n(out, -1, 3) != out) return 1;
  if (std::copy_n(in, 0, out) != out || std::copy_n(in, -3, out) != out)
    return 2;
  unsigned char n = 2;
  if (std::fill_n(out, n, 9) != out + 2 || out[1] != 9) return 3;
  if (std::copy_n(in, n, out) != out + 2 || out[2] != 0) return 4;
  return out[0] + out[1];
}
static_assert(check() == 42);
int main() { return check(); }
