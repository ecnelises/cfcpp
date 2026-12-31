/* cf-test
purpose = "Consume a single-pass input sequence exactly once for each specialization."
clauses = ["vector.cons", "vector.bool", "input.iterators"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <vector>

struct Input {
  using iterator_category = std::input_iterator_tag;
  using value_type = int;
  using pointer = int *;
  using reference = int &;
  using difference_type = std::ptrdiff_t;
  int **cursor;
  int &operator*() const { return **cursor; }
  Input &operator++() {
    ++*cursor;
    return *this;
  }
  struct Post {
    int *old;
    int &operator*() const { return *old; }
  };
  Post operator++(int) {
    auto p = *cursor;
    ++*this;
    return {p};
  }
  friend bool operator==(Input a, Input b) { return *a.cursor == *b.cursor; }
};
int main() {
  int a[] = {17, 0, 25};
  int *p = a, *end = a + 3;
  std::vector<int> ints(Input{&p}, Input{&end});
  if (p != end || ints.size() != 3 || ints[1] != 0)
    return 1;
  p = a;
  std::vector<bool> bits(Input{&p}, Input{&end});
  if (p != end || bits.size() != 3 || !bits[0] || bits[1] || !bits[2])
    return 2;
  return ints[0] + ints[2];
}
