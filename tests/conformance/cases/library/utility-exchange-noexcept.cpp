/* cf-test
purpose = "Verify C++23 conditional noexcept specification of std::exchange (P2401R0)."
clauses = ["utility.exchange"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
#include <utility>

struct NothrowBox {
  int v;
  constexpr NothrowBox(int x) noexcept : v(x) {}
  constexpr NothrowBox(NothrowBox &&o) noexcept : v(o.v) {}
  constexpr NothrowBox &operator=(NothrowBox &&o) noexcept {
    v = o.v;
    return *this;
  }
};

struct MayThrowMove {
  int v;
  MayThrowMove(int x) noexcept : v(x) {}
  MayThrowMove(MayThrowMove &&o) noexcept(false) : v(o.v) {}
  MayThrowMove &operator=(MayThrowMove &&o) noexcept {
    v = o.v;
    return *this;
  }
};

struct MayThrowAssign {
  int v;
  MayThrowAssign(int x) noexcept : v(x) {}
  MayThrowAssign(MayThrowAssign &&o) noexcept : v(o.v) {}
  MayThrowAssign &operator=(MayThrowAssign &&o) noexcept(false) {
    v = o.v;
    return *this;
  }
};

#if __cplusplus >= 202302L
static_assert(noexcept(std::exchange(std::declval<int &>(), 1)));
static_assert(
    noexcept(std::exchange(std::declval<NothrowBox &>(), NothrowBox{1})));
static_assert(
    !noexcept(std::exchange(std::declval<MayThrowMove &>(), MayThrowMove{1})));
static_assert(!noexcept(
    std::exchange(std::declval<MayThrowAssign &>(), MayThrowAssign{1})));
#endif

constexpr int run_exchange() {
  int x = 42;
  int old = std::exchange(x, 7);
  return old + x - 7;
}
static_assert(run_exchange() == 42);

int main() {
  NothrowBox b{42};
  auto old = std::exchange(b, NothrowBox{1});
  return b.v == 1 ? old.v : 1;
}
