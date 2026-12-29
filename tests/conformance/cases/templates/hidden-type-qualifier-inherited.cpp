/* cf-test
purpose = "Lookup of a qualifier finds a class nested in a base class."
clauses = ["basic.lookup.qual"]
mode = "run"
result = 42
*/
struct B {
  struct M {
    using U = int;
  };
};
struct X : B {
  int M;
  M::U field;
};
int main() {
  X x{};
  x.field = 42;
  return x.field;
}
