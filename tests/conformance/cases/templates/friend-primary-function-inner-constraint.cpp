/* cf-test
purpose = "Merge equivalent constraints involving only the function template head."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<class T> struct X {
  template<class U>
    requires(sizeof(U) > 0)
  friend int f(U);
};
template<class V>
  requires(sizeof(V) > 0)
int f(V) {
  return 42;
}
int main() { return f(X<int>{}); }
