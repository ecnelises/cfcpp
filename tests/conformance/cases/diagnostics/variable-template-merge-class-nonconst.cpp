/* cf-test
purpose = "Reject an in-class non-inline initializer for a non-const int specialization."
clauses = ["class.static.data", "temp.inst"]
mode = "diagnose"
code = "E.member.initializer"
*/
struct X {
  template<class T> static T v = 42; // cf-fail
};
int main() { return X::v<int>; }
