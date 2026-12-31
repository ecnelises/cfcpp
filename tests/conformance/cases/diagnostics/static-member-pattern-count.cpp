/* cf-test
purpose = "Reject an incomplete pattern argument list before use."
clauses = ["temp.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct A {
  template<class T, class U> static constexpr int v = 0;
};
template<class U> constexpr int A::v<U *> = 42; // cf-fail
int main() { return A::v<int *, int>; }
