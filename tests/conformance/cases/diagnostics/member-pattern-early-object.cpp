/* cf-test
purpose = "Reject an object definition before its nested class is complete."
clauses = ["temp.inst"]
mode = "diagnose"
code = "E.sema"
*/
template<class T> struct X {
  struct S;
};
X<int>::S s; // cf-fail
template<class T> struct X<T>::S {
  T n;
};
int main() { return 42; }
