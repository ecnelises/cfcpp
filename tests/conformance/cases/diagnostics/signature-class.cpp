/* cf-test
purpose = "Keep a member lookup failure produced while instantiating a separate class template."
clauses = ["temp.deduct", "temp.inst"]
mode = "diagnose"
code = "E.lookup.name"
*/
template <class T> struct Wrapper {
  using type = decltype(T::missing()); // cf-fail
};
template <class T> auto test(T) -> typename Wrapper<T>::type;
int test(...) { return 42; }
int main() { return test(1); }
