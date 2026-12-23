/* cf-test
purpose = "Sample from a single-pass input with a distinct sentinel."
clauses = ["alg.random.sample"]
mode = "run"
result = 42
hosted = true
*/
#include <algorithm>
#include <random>
struct Stop { int position; };
struct Input {
  using iterator_concept = std::input_iterator_tag;
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  int *pos;
  int operator*() const { return *pos; }
  Input &operator++() {
    ++*pos;
    return *this;
  }
  void operator++(int) { ++*pos; }
  bool operator==(Stop last) const { return *pos == last.position; }
};
static_assert(std::input_iterator<Input> && !std::forward_iterator<Input>);
int main() {
  int pos = 0;
  int out[4]{-1, -1, -1, -1};
  std::minstd_rand gen;
  auto end = std::ranges::sample(Input{&pos}, Stop{30}, out, 3, gen);
  if (pos != 30 || end != out + 3 || out[3] != -1)
    return 1;
  for (int i = 0; i < 3; ++i) {
    if (out[i] < 0 || out[i] >= 30)
      return 2;
    for (int j = 0; j < i; ++j)
      if (out[j] == out[i])
        return 3;
  }
  return 42;
}
