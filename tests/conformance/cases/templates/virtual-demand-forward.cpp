/* cf-test
purpose = "Resolve members of a forward declared type at the final instantiation point."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
struct Later;
template<class T> struct S {
  virtual int f() { return T::k; }
};
S<Later> s;
struct Later {
  static constexpr int k = 42;
};
int main() { return s.f(); }
