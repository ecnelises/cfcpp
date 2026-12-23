/* cf-test
purpose = "Deduce the return type when a separately defined member is used."
clauses = ["temp.mem.func","dcl.spec.auto"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T n;
  auto f() const;
};
template <class U> auto X<U>::f() const { return n; }
int main() { return X<int>{42}.f(); }
