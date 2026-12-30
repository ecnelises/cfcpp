/* cf-test
purpose = "A dependent noexcept parameter still requires structural deduction."
clauses = ["temp.deduct.call"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> struct I {
  using type = T;
};
template<class T, bool B>
int call(T a, int (*f)(typename I<T>::type) noexcept(B)) {
  return B ? f(a) : 0;
}
int main() {
  return call(40, [](int i) noexcept { return i + 2; }); // cf-fail
}
