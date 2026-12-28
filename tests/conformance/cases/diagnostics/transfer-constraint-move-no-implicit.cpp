/* cf-test
purpose = "An unsatisfied move constructor is declared and cannot be replaced by an implicit operation."
clauses = ["class.copy.ctor", "special", "temp.constr.order"]
mode = "diagnose"
code = "E.copy.deleted"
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
};
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(static_cast<Y &&>(y)); // cf-fail
  return z.n;
}
