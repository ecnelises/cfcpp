/* cf-test
purpose = "Substitute both the template-id and parameter in a friend declaration."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> int f(T);
template<class T> class X {
  friend int f<T>(T);
  static constexpr int x = 42;
};
template<class T> int f(T) { return X<T>::x; }
int main() { return f(1); }
