/* cf-test
purpose = "The nested-name-specifier can contain a disambiguated dependent member template"
clauses = ["temp.constr.decl","temp.names"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Rule {
  template <class U> struct For {
    static constexpr bool value = sizeof(T) == sizeof(U);
  };
};
template <class T, class U>
  requires Rule<T>::template
For<U>::value constexpr int f(T, U) {
  return 42;
}
int main() { return f(1, 2); }
