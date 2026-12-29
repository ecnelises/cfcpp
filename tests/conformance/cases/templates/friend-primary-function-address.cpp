/* cf-test
purpose = "Take the address after completing an earlier ADL use."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class U> struct X {
  template<class T> friend int f(X, T);
};
int a() { return f(X<int>{}, 1); }
template<class T> int f(X<int>, T) { return 21; }
int main() {
  int (*p)(X<int>, int) = f<int>;
  return a() + p({}, 1);
}
