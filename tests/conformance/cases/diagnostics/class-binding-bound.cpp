/* cf-test
purpose = "An injected qualifier does not change a negative array bound."
clauses = ["temp.inst", "dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
template<class T> struct X {
  static constexpr int n = -1;
  T a[X::n]; // cf-fail
};
int main() { return sizeof(X<int>); }
