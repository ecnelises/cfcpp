/* cf-test
purpose = "Preserve the member pointer variable's initialized value."
clauses = ["class.static.data", "dcl.ptr"]
mode = "run"
result = 42
*/
int a = 42;
struct X {
  template<class T> static T *v;
};
template<class U> U *X::v = &a;
int main() { return *X::v<int>; }
