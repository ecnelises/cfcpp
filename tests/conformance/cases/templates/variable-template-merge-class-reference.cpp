/* cf-test
purpose = "Bind a declared static reference to an object at its definition."
clauses = ["class.static.data", "dcl.ref"]
mode = "run"
result = 42
*/
int a = 42;
struct X {
  template<class T> static T &v;
};
template<class U> U &X::v = a;
int main() { return X::v<int>; }
