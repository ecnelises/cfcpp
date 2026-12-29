/* cf-test
purpose = "Reject a derived class whose nested base is final."
clauses = ["temp.mem.class"]
mode = "diagnose"
code = "E.class.final"
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S final {
  T n;
};
struct Y : X<int>::S {}; // cf-fail
int main() { return 42; }
