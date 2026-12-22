/* cf-test
purpose = "Memberwise move construction and assignment propagate xvalues to class subobjects."
clauses = ["class.copy.ctor","class.copy.assign"]
mode = "run"
result = 42
*/
#include <utility>
struct Box {
  int n;
  Box(int v) : n(v) {}
  Box(const Box&) = delete;
  Box(Box&& other) noexcept : n(std::exchange(other.n, 0)) {}
  Box& operator=(Box&& other) noexcept {
    n=std::exchange(other.n, 0);
    return *this;
  }
};
struct Wrapper { Box box; };
int main() {
  Wrapper a{42};
  Wrapper b(std::move(a));
  Wrapper c{3};
  c=std::move(b);
  return a.box.n == 0 && b.box.n == 0 ? c.box.n : 1;
}
