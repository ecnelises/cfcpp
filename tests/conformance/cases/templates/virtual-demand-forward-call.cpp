/* cf-test
purpose = "A runtime call can precede completion of its virtual implementation dependency."
clauses = ["temp.inst", "temp.point"]
mode = "run"
result = 42
*/
struct Later;
template<class T> struct S {
  virtual int f() { return T::k; }
};
S<Later> s;
int call() { return s.f(); }
struct Later {
  static constexpr int k = 42;
};
int main() { return call(); }
