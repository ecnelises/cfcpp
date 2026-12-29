/* cf-test
purpose = "Do not grant access through a different outer argument."
clauses = ["temp.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> class X {
  template<class U> friend int f(T, U);
  static constexpr int n = 42;
};
template<class U> int f(int, U) {
  return X<char>::n; // cf-fail
}
int main() { return f(5, 1); }
