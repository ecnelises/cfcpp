/* cf-test
purpose = "Support C++26 splices and decltype specifiers in constructor mem-initializer lists, including bases, template bases, delegating constructors, namespace qualifiers, and reflection NTTPs."
clauses = ["class.base.init", "basic.splice"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

namespace NS {
struct Base {
  int x;
  constexpr Base(int v) : x(v) {}
};
} // namespace NS

template <class T> struct TBase {
  T y;
  constexpr TBase(T v) : y(v) {}
};

struct Derived : [:^^NS::Base:], [:^^TBase:]<int> {
  constexpr Derived(int a, int b)
      : [:^^NS::Base:](a), [:^^TBase:]<int>(b) {}
  constexpr Derived(int total) : [:^^Derived:](total - 2, 2) {}
};

struct ViaQualified : NS::Base {
  constexpr ViaQualified(int v) : [:^^NS:]::Base(v) {}
};

struct ViaTypename : NS::Base, TBase<int> {
  constexpr ViaTypename(int a, int b)
      : typename [:^^NS::Base:](a), typename template [:^^TBase:]<int>(b) {}
};

struct ViaDecltype : NS::Base {
  constexpr ViaDecltype(int v) : decltype(NS::Base{0})(v) {}
};

template <auto R> struct Wrap : [:R:] {
  constexpr Wrap(int v) : [:R:](v) {}
};

constexpr int check_all() {
  Derived d(10);
  ViaQualified q(8);
  ViaTypename t(4, 6);
  ViaDecltype dc(7);
  Wrap<^^NS::Base> w(7);
  return d.x + d.y + q.x + t.x + t.y + dc.x + w.x;
}

static_assert(check_all() == 42);

int main() { return check_all(); }
