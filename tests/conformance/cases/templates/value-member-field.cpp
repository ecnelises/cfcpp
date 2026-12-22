/* cf-test
purpose = "A pointer to a data member can select an object member through a value parameter"
clauses = ["temp.param","temp.arg.nontype"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
template <auto f> int g(X x) { return x.*f; }
int main() { return g<&X::n>(X{42}); }
