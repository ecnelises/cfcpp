/* cf-test
purpose = "Deduce the member class even when its function parameter type is non-deduced."
clauses = ["temp.deduct.call"]
mode = "run"
result = 42
*/
struct X {
  int inc(int v) { return v + 2; }
};
template<class T> struct I {
  using type = T;
};
template<class T, class C> int call(T a, int (C::*f)(typename I<T>::type)) {
  return (C{}.*f)(a);
}
int main() { return call(40, &X::inc); }
