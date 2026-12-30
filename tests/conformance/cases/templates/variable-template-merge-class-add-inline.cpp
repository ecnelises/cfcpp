/* cf-test
purpose = "An out-of-class definition may introduce inline."
clauses = ["class.static.data", "dcl.inline"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class T> inline T X::v = 42;
int main() { return X::v<int>; }
