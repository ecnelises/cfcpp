/* cf-test
purpose = "An unsatisfied copy assignment operator is declared and cannot be replaced by an implicit operation."
clauses = ["class.copy.assign", "special", "temp.constr.order"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T>
concept Any = sizeof(T) > 0;
template<class T>
concept Wide = Any<T> && (sizeof(T) > 4);
template<class T> struct X {
  int n;
  X() = default;
  X &operator=(const X &)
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
  z = y; // cf-fail
  return z.n;
}
