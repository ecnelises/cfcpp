/* cf-test
purpose = "Deduce the exception specification from an actual function pointer."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
template<class T> struct I {
  using type = T;
};
template<class T, bool B>
int call(T a, int (*f)(typename I<T>::type) noexcept(B)) {
  return B ? f(a) : 0;
}
int main() {
  return call(40, +[](int i) noexcept { return i + 2; });
}
