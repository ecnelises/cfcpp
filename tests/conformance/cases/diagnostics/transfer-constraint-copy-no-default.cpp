/* cf-test
purpose = "An unsatisfied defaulted copy constructor is unavailable at the call."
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
  X(const X &)
    requires Wide<T>
  = default;
};
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(y); // cf-fail
  return z.n;
}
