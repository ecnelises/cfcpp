/* cf-test
purpose = "Enforce private access on a value with a dependent initializer."
clauses = ["class.access", "temp.inst"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
private:
  enum E { v = K };
};
using X = A<42>;
int main() { return X::v; } // cf-fail
