/* cf-test
purpose = "Skip the more constrained copy constructor when its requirement is false."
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
  X(const X &)
    requires Wide<T>
  {
    n = 1;
  }
  X(const X &) noexcept
    requires Any<T>
  {
    n = 42;
  }
};
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(y);
  return z.n;
}
