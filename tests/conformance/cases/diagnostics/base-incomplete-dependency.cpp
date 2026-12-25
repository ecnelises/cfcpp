/* cf-test
purpose = "A required nested base must be complete when its derived class is instantiated."
clauses = ["class.derived", "temp.inst"]
mode = "diagnose"
code = "E.class.base"
*/
template<class T> struct Family {
  struct Base;
  struct Child : Base {}; // cf-fail
};
int main() { Family<int>::Child c; return 42; }
