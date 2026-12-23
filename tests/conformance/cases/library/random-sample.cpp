/* cf-test
purpose = "Select a stable subsequence and clamp a request to the input size."
clauses = ["alg.random.sample"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <random>
int main() {
  std::minstd_rand gen(42);
  int data[]{1, 2, 3, 4, 5, 6};
  int out[7]{};
  if (std::sample(data, data + 6, out, 0, gen) != out)
    return 1;
  if (std::ranges::sample(data, out, 3, gen) != out + 3)
    return 2;
  if (out[0] < 1 || out[0] >= out[1] || out[1] >= out[2] || out[2] > 6 || out[3])
    return 3;
  if (std::sample(data, data + 6, out, 9, gen) != out + 6 || out[6])
    return 4;
  return std::equal(data, data + 6, out) ? 42 : 5;
}
