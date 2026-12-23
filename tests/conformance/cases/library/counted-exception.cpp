/* cf-test
purpose = "Restore the count if the input iterator throws from postincrement"
clauses = ["counted.iter.nav"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
struct Input {
  using difference_type = std::ptrdiff_t;
  using value_type = int;
  using iterator_concept = std::input_iterator_tag;
  int *p;
  int &operator*() const { return *p; }
  Input &operator++() {
    ++p;
    return *this;
  }
  int operator++(int) {
    if (!*p)
      throw 1;
    return *p++;
  }
};
int main() {
  int a[] = {0, 39};
  std::counted_iterator i(Input{a}, 2);
  try {
    i++;
  } catch (int) {
    if (i.count() != 2)
      return 1;
  }
  a[0] = 3;
  int n = i++;
  return i.count() == 1 ? n + *i : 0;
}
