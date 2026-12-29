/* cf-test
purpose = "Honor a leading global scope operator even when a field hides the name."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
double n;
struct A {
  int n;
  struct B {
    decltype(::n) x;
  };
};
int main() {
  using X = A::B;
  return sizeof(X) + 34;
}
