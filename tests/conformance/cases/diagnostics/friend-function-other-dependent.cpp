/* cf-test
purpose = "The friend of another class specialization cannot use this member."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> int f(T);
template<class T> class X {
  friend int f<T>(T);
  static constexpr int x = 42;
};
template<class T> int f(T) {
  return X<char>::x; // cf-fail
}
int main() { return f(1); }
