/* cf-test
purpose = "A qualified functional cast can use an object with the same spelling as its qualifier."
clauses = ["basic.lookup.qual", "basic.lookup.unqual"]
mode = "run"
result = 42
*/
struct A {
  using Tag = int;
};
using C = A;
int main() {
  int C = 42;
  return C::Tag(C);
}
