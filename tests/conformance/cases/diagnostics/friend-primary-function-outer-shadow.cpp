/* cf-test
purpose = "Keep a differing enclosing parameter out of the grant."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> class X {
  template<class U> friend int f(X<U>, T);
  static constexpr int n = 42;
};
template<class U> int f(X<U>, int) {
  return X<double>::n; // cf-fail
}
int main() { return f(X<char>{}, 1); }
