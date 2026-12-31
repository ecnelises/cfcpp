/* cf-test
purpose = "Copy a forward iterator pair without instantiating random-access subtraction."
clauses = ["vector.cons", "iterator.traits", "forward.iterators"]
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
  int data[] = {12, 17, 13};
  I first{data}, last{data + 3};
  std::vector<int> v(first, last);
  if (v.size() != 3 || first.p != data)
    return 1;
  return v[0] + v[1] + v[2];
}
