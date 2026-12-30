/* cf-test
purpose = "A static array specialization uses the elements supplied by its definition."
clauses = ["class.static.data", "dcl.array"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v[2];
};
template<class U> U X::v[2] = {20, 22};
int main() { return X::v<int>[0] + X::v<int>[1]; }
