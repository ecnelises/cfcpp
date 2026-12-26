/* cf-test
purpose = "Support P2162R2 std::visit and std::visit<R> on publicly and unambiguously derived std::variant types, including ones named V, while rejecting private and ambiguous inheritance."
clauses = ["variant.visit"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
#include <variant>

struct V : std::variant<int, double> {
  using variant::variant;
};

class Priv : private std::variant<int, double> {
public:
  using variant::variant;
};

struct Amb : std::variant<int>, std::variant<double> {};

struct Visitor {
  constexpr int operator()(int x) const { return x; }
  constexpr int operator()(double d) const { return int(d); }
};

struct PairVisitor {
  constexpr int operator()(int a, int b) const { return a + b; }
  constexpr int operator()(int a, double b) const { return a + int(b); }
  constexpr int operator()(double a, int b) const { return int(a) + b; }
  constexpr int operator()(double a, double b) const { return int(a) + int(b); }
};

template <class T>
concept Visitable = requires(T &&x) { std::visit(Visitor{}, static_cast<T &&>(x)); };

static_assert(Visitable<V &>);
static_assert(Visitable<const V &>);
static_assert(Visitable<V &&>);
static_assert(!Visitable<Priv &>);
static_assert(!Visitable<Amb &>);

constexpr int check_constexpr() {
  V a = 20;
  const V b = 22.5;
  return std::visit(Visitor{}, a) + std::visit<int>(Visitor{}, b);
}
static_assert(check_constexpr() == 42);

int main() {
  V a = 20;
  const V b = 22.0;
  int r1 = std::visit(Visitor{}, a);
  int r2 = std::visit<int>(Visitor{}, b);
  int r3 = std::visit(Visitor{}, V{42});
  int r4 = std::visit(PairVisitor{}, a, b);
  if (r1 != 20 || r2 != 22 || r3 != 42 || r4 != 42)
    return 1;
  return r4;
}
