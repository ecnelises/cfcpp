/* cf-test
purpose = "An unsatisfied deleted copy constructor still affects implicit declaration."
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
  = delete;
};
int main() {
  using Y = X<int>;
  Y y;
  y.n = 42;
  Y z(y); // cf-fail
  return z.n;
}
