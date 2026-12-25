/* cf-test
purpose = "Contracts enforce preconditions and postcondition result bindings on aggregate returns, generic lambdas, and mutable capturing lambdas."
clauses = ["dcl.contract.func"]
mode = "run"
result = 42
years = [26]
*/
struct Pair {
  int x;
  int y;
};

constexpr Pair make_pair(const int a, const int b) pre(a > 0)
    post(r : r.x == a && r.y == b) {
  return {a, b};
}

template <class T>
constexpr auto double_it(const T x) pre(x > 0) post(r : r == x + x) {
  return x + x;
}

constexpr auto bump = [](const auto x) pre(x >= 0) post(r : r == x + 1) {
  return x + 1;
};

static_assert(make_pair(10, 32).x + make_pair(10, 32).y == 42);
static_assert(double_it(21) == 42);
static_assert(bump(41) == 42);

int main() {
  int k = 10;
  auto lambda = [k](const int x) mutable pre(k > 0) post(r : r == x + k) {
    k += 2;
    return x + k;
  };
  auto p = make_pair(10, 20);
  if (p.x + p.y != 30)
    return 1;
  return lambda(30);
}
