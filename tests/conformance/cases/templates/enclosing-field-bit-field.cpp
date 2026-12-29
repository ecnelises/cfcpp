/* cf-test
purpose = "Use the underlying declared type of a bit-field."
clauses = ["dcl.type.decltype", "class.bit"]
mode = "run"
result = 42
*/
struct A {
  unsigned n : 2;
  struct B {
    decltype(n) x;
  };
};
int main() {
  using X = A::B;
  return X{42}.x;
}
