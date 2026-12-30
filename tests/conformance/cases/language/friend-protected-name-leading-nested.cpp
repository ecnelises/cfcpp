/* cf-test
purpose = "Check a nested return type after binding the member definition."
clauses = ["class.friend", "class.nest"]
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
  static B::N read();
};
B::N F::read() { return {42}; }
int main() { return F::read().x; }
