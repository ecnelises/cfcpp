/* cf-test
purpose = "Use the const copy fallback for an rvalue when the move constructor is unsatisfied."
clauses = ["class.copy.ctor", "special", "temp.constr.order"]
mode = "run"
result = 42
*/
template<class T>
concept Any = sizeof(T) > 0;
template<class T>
concept Wide = Any<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;
  X() = default;
  X(X &&)
    requires Wide<T>
  {
    n = 1;
  }
  X(const X &) noexcept { n = 42; }
};
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
