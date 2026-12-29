/* cf-test
purpose = "Substitute a Boolean argument into the defining constraint."
clauses = ["temp.friend"]
mode = "run"
result = 42
*/
template<bool A> struct X {
  template<class U>
    requires A
  friend int f(U) {
    return 42;
  }
};
int main() {
  X<false> x;
  return f(X<true>{});
}
