/* cf-test
purpose = "The assertion uses the constant from this specialization."
clauses = ["temp.inst", "class.static.data"]
mode = "diagnose"
code = "E.static_assert"
*/
template<class T> struct X {
  static constexpr auto n = sizeof(T);
  static_assert(X<T>::n == 4); // cf-fail
};
int main() { return sizeof(X<char>); }
