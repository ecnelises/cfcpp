/* cf-test
purpose = "A dependent array alias has to satisfy the array bound requirements."
clauses = ["temp.inst", "dcl.array"]
mode = "diagnose"
code = "E.type.array"
*/
template<class T> struct X {
  static constexpr int n = -1;
  using A = T[n]; // cf-fail
};
int main() { return sizeof(X<int>); }
