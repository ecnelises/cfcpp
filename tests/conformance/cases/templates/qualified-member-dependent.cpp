/* cf-test
purpose = "Dependent qualification can disambiguate a member function template with explicit type arguments"
clauses = ["class.static.mfct","temp.mem","temp.names"]
mode = "constexpr"
*/
template <class T> struct X {
  template <class U> static constexpr U get(T n) { return n; }
};
template <class T> constexpr long convert(T n) {
  return X<T>::template get<long>(n);
}
static_assert(convert(42) == 42);
