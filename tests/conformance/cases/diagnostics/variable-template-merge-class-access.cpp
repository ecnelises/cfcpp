/* cf-test
purpose = "An out-of-class definition does not make the private member public."
clauses = ["class.static.data", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class X {
  template<class T> static int v;
};
template<class T> int X::v = 42;
int main() { return X::v<int>; } // cf-fail
