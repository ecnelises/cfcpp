/* cf-test
purpose = "The stronger move constructor wins when both requirements hold."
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
    n = 42;
  }
  X(X &&)
    requires Any<T>
  {
    n = 1;
  }
};
int main() {
  using Y = X<long long>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y));
  return z.n;
}
