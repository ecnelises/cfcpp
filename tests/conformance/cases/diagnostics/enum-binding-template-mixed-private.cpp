/* cf-test
purpose = "Reject an inaccessible enumerator in a specialization with ordinary methods."
clauses = ["class.access", "temp.inst"]
mode = "diagnose"
code = "E.member.access"
*/
template<int K> struct A {
  static int f() { return K; }

private:
  enum E { v = K };
};
using X = A<42>;
int main() { return X::v; } // cf-fail
