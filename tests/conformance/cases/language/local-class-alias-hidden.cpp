/* cf-test
purpose = "Keep independent class aliases in sibling blocks with the same class name."
clauses = ["basic.lookup.qual", "basic.scope.block"]
mode = "run"
result = 42
*/
int main() {
  int total = 0;
  {
    struct A { using type = long; };
    A::type x = 40;
    total += x;
  }
  {
    struct A { using type = short; };
    A::type x = 2;
    total += x;
  }
  return total;
}
