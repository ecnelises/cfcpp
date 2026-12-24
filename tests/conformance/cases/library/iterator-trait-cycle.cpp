/* cf-test
purpose = "Obtain associated types before testing a legacy iterator for equality."
clauses = ["iterator.traits", "incrementable.traits", "readable.traits", "iterator.concept.winc"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>

struct Cursor {
  using value_type = int;
  using difference_type = long;
  int *p;
  int &operator*() const { return *p; }
  Cursor &operator++() {
    ++p;
    return *this;
  }
  Cursor operator++(int) {
    auto old = *this;
    ++*this;
    return old;
  }
  template <class T>
    requires std::weakly_incrementable<T> && std::same_as<T, Cursor>
  friend bool operator==(Cursor a, T b) {
    return a.p == b.p;
  }
};
static_assert(std::weakly_incrementable<Cursor>);
static_assert(std::same_as<std::iter_value_t<Cursor>, int>);
static_assert(std::same_as<std::iter_difference_t<Cursor>, long>);
static_assert(std::same_as<std::iterator_traits<Cursor>::iterator_category,
                           std::forward_iterator_tag>);

int main() { return 42; }
