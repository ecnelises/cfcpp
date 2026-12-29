/* cf-test
purpose = "A class constant is not necessarily a valid alignment."
clauses = ["temp.inst", "dcl.align"]
mode = "diagnose"
code = "E.attr.alignas"
*/
template<class T> struct X {
  static constexpr int n = 3;
  alignas(n) char a; // cf-fail
};
int main() { return sizeof(X<int>); }
