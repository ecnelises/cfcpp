/* cf-test
purpose = "Resolve an earlier function declaration when its definition appears later."
clauses = ["temp.inst","class.member.lookup"]
mode = "run"
result = 42
*/
template <class T> struct X {
  static T get();
  inline static T first = get();
};
template <class T> T X<T>::get() { return 42; }
int main() { return X<int>::first; }
