/* cf-test
purpose = "Use the forward category for packed vector construction too."
clauses = ["vector.bool", "vector.cons", "iterator.traits"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <type_traits>
#include <vector>

template <class Category> struct Iter {
  using iterator_category = Category;
  using value_type = int;
  using pointer = int *;
  using reference = int &;
  using difference_type = std::ptrdiff_t;
  pointer p;

  int &operator*() const { return *p; }
  Iter &operator++() {
    ++p;
    return *this;
  }
  Iter operator++(int) {
    auto old = *this;
    ++*this;
    return old;
  }
  friend bool operator==(Iter a, Iter b) { return a.p == b.p; }
  friend difference_type operator-(Iter a, Iter b) {
    static_assert(std::is_base_of_v<std::random_access_iterator_tag, Category>);
    return a.p - b.p;
  }
};
using I = Iter<std::forward_iterator_tag>;
static_assert(std::forward_iterator<I>);

int main() {
  int data[] = {1, 0, -2, 1};
  std::vector<bool> v(I{data}, I{data + 4});
  return v.size() == 4 && v[0] && !v[1] && v[2] && v[3] ? 42 : 1;
}
