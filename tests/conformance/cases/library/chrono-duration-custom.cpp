/* cf-test
purpose = "Use specialized duration values for a user-defined representation and epoch."
clauses = ["time.duration.special", "time.traits.duration.values", "time.point.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <chrono>
struct Count {
  int n;
  constexpr Count(int x = 0) : n(x) {}
  constexpr Count &operator+=(const Count &b) {
    n += b.n;
    return *this;
  }
};
template <> struct std::chrono::duration_values<Count> {
  static constexpr Count zero() noexcept { return 7; }
  static constexpr Count min() noexcept { return -5; }
  static constexpr Count max() noexcept { return 88; }
};
using D = std::chrono::duration<Count>;
struct Epoch {};
static_assert(D::zero().count().n == 7);
static_assert(D::min().count().n == -5);
static_assert(
    std::chrono::time_point<Epoch, D>{}.time_since_epoch().count().n == 7);
int main() {
  D d = D::zero();
  d += D(35);
  return d.count().n;
}
