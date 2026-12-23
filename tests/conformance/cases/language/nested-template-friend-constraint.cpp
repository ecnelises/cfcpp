/* cf-test
purpose = "Match operator templates across nested specializations with constraints."
clauses = ["temp.friend", "basic.lookup.argdep", "temp.constr"]
mode = "run"
result = 42
*/
namespace lib {
struct Outer {
  template <class T> class Inner {
    T value;

  public:
    constexpr Inner(T v) : value(v) {}
    constexpr T get() const { return value; }
    template <class U>
      requires(sizeof(U) > 0)
    friend constexpr bool operator==(const Inner &a,
                                     const Inner<U> &b) noexcept {
      return a.value == b.get();
    }
  };
};
} // namespace lib
constexpr lib::Outer::Inner<short> a(42);
constexpr lib::Outer::Inner<int> b(42);
static_assert(a == b);
int main() { return b == a ? 42 : 1; }
