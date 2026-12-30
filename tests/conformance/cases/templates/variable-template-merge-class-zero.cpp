/* cf-test
purpose = "A definition without an initializer provides zero-initialized storage."
clauses = ["class.static.data", "basic.def"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
template<class T> T X::v;
int main() { return X::v<int> + 42; }
