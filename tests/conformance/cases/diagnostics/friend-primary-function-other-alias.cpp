/* cf-test
purpose = "Check the meaning of an alias before granting friendship."
clauses = ["temp.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  using I = char;
  template<class T> friend int f(I, T);

private:
  static constexpr int n = 42;
};
template<class T> int f(int, T) {
  return X::n; // cf-fail
}
int main() { return f(5, 1); }
