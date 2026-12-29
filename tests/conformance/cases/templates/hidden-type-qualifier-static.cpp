/* cf-test
purpose = "A static member does not hide the qualifier of a field type."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct M {
  using A = int;
};
struct X {
  static constexpr int M = 1;
  M::A a;
};
int main() { return X{42}.a; }
