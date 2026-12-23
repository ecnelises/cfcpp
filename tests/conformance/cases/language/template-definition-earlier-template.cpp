/* cf-test
purpose = "Use a preceding member template with its definition outside the class."
clauses = ["class.member.lookup","temp.mem"]
mode = "run"
result = 42
*/
template <class T> struct X {
  template <class U> static T get(U);
  inline static T value = get(42);
};
template <class T> template <class U> T X<T>::get(U u) { return u; }
int main() { return X<int>::value; }
