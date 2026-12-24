/* cf-test
purpose = "Honor the input iterator move customization and accept a distinct sentinel."
clauses = ["uninitialized.move", "iterator.cust.move", "specialized.destroy"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
#include <memory>
namespace r = std::ranges;
struct Input {
  using difference_type = long;
  using value_type = int;
  int *p;
  int &operator*() const noexcept { return *p; }
  Input &operator++() noexcept {
    ++p;
    return *this;
  }
  void operator++(int) noexcept { ++p; }
  friend int iter_move(Input c) noexcept { return *c.p + 1; }
};
struct End {
  int *p;
  friend bool operator==(Input i, End e) noexcept { return i.p == e.p; }
};
int main() {
  static_assert(std::input_iterator<Input>);
  int a[] = {19, 21};
  auto p = std::allocator<int>().allocate(2);
  auto result = r::uninitialized_move(Input{a}, End{a + 2}, p, p + 2);
  int n = p[0] + p[1];
  r::destroy(Input{p}, End{p + 2});
  std::allocator<int>().deallocate(p, 2);
  return result.in.p == a + 2 ? n : 1;
}
