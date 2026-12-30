/* cf-test
purpose = "Accumulate values of a renamed member parameter pack."
clauses = ["class.static.data", "temp.variadic"]
mode = "run"
result = 42
*/
struct X {
  template<int... I> static int v;
};
template<int... J> int X::v = (0 + ... + J);
int main() { return X::v<20, 22>; }
