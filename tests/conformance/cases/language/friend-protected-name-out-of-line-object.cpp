/* cf-test
purpose = "Resolve the static data member owner before checking a leading type."
clauses = ["class.friend", "class.static.data"]
mode = "run"
result = 42
*/
struct F;
struct A {
protected:
  using I = int;
  struct N {
    int x;
  };
};
struct B : A {
  friend struct F;
};
struct F {
  static B::I value;
};
B::I F::value = 42;
int main() { return F::value; }
