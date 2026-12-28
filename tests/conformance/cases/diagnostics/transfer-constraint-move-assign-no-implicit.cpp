/* cf-test
purpose = "An unsatisfied move assignment operator is declared and cannot be replaced by an implicit operation."
clauses = ["class.copy.assign", "special", "temp.constr.order"]
mode = "diagnose"
code = "E.assign.deleted"
*/
template<class T>
concept Any = sizeof(T) > 0;
template<class T>
concept Wide = Any<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(X &&)
    requires Wide<T>
  {
    n = 1;
    return *this;
  }
};
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z;
  z = static_cast<Y &&>(y); // cf-fail
  return z.n;
}
