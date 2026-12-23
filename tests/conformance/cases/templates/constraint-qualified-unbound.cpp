/* cf-test
purpose = "An unused qualified constraint does not instantiate the predicate template"
clauses = ["temp.constr.decl","temp.inst"]
mode = "run"
result = 42
hosted = false
*/
template <class T> struct Only {
  static constexpr bool valid = sizeof(typename T::type) > 0;
};
template <class T>
  requires Only<T>::valid
int f(T) {
  return 0;
}
int main() { return 42; }
