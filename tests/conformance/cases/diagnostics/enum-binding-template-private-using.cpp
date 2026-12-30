/* cf-test
purpose = "Reject a using-declaration naming a private base enumerator."
clauses = ["class.access", "namespace.udecl"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
private:
  enum E { v = K };
};
using X = A<42>;
struct B : X {
  using X::v; // cf-fail
};
int main() { return B::v; }
