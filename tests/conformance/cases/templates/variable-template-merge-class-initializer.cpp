/* cf-test
purpose = "A constexpr static member template is implicitly inline."
clauses = ["class.static.data", "dcl.constexpr"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static constexpr int v = 42;
};
int main() { return X::v<int>; }
