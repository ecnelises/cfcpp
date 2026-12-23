/* cf-test
purpose = "Advancing a forward-only iterator by a negative count violates its precondition"
clauses = ["iterator.operations"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
*/
#include <iterator>
struct Iter {
  using difference_type = int;
  using value_type = int;
  int *p;
  int &operator*() const { return *p; }
  Iter &operator++() {
    ++p;
    return *this;
  }
  Iter operator++(int) {
    auto t = *this;
    ++*this;
    return t;
  }
  bool operator==(const Iter &) const = default;
};
int main() {
  int a[] = {1, 2};
  Iter f{a + 1};
  std::advance(f, -1); // cf-fail
  return 0;
}
