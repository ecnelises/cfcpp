/* cf-test
purpose = "A later copy assignment operator with unsatisfied constraints does not hide an earlier viable overload."
clauses = ["class.copy.assign", "special", "temp.constr.order"]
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
  X &operator=(const X &) noexcept
    requires Any<T>
  {
    n = 42;
    return *this;
  }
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
  z = y;
  return z.n;
}
