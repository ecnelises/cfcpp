/* cf-test
purpose = "Look up a nested type alias after leaving the body of a local class."
clauses = ["basic.lookup.qual", "class.nest"]
mode = "run"
result = 42
*/
int main() {
  struct X {
    using type = int;
    struct Y { using type = int; };
  };
  X::type x = 40;
  X::Y::type y = 2;
  return x+y;
}
