/* cf-test
purpose = "Reject an inherited private enumerator of a type specialization."
clauses = ["class.access", "class.member.lookup"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> class A {
  enum E { v = 42 };
};
using X = A<char>;
struct B : X {};
int main() { return B::v; } // cf-fail
