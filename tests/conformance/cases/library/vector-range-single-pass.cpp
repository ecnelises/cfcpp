/* cf-test
purpose = "Call begin once and dereference each sized input element once."
clauses = ["vector.cons"]
mode = "run"
result = 42
hosted = true
years = [23,26]
reference_requires = {__cpp_lib_containers_ranges = 202202}
*/
#include <vector>
#include <type_traits>
struct I {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using iterator_concept = std::input_iterator_tag;
  int *p;
  int *c;
  int operator*() const {
    ++*c;
    return *p;
  }
  I &operator++() {
    ++p;
    return *this;
  }
  void operator++(int) { ++p; }
  friend bool operator==(I i, int *e) { return i.p == e; }
};
struct R {
  int *p;
  int starts = 0, reads = 0;
  I begin() {
    ++starts;
    return {p, &reads};
  }
  int *end() { return p + 2; }
  unsigned size() const { return 2; }
};
int main() {
  int a[] = {40, 2};
  R r{a};
  std::vector<int> v(std::from_range, r);
  return r.starts == 1 && r.reads == 2 ? v.front() + v.back() : 1;
}
