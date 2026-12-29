/* cf-test
purpose = "Find a field ahead of the variable in the same namespace."
clauses = ["basic.lookup.unqual"]
mode = "run"
result = 42
*/
namespace A {
int n = 42;
struct P {
  double n;
  struct B {
    decltype(n) x;
  };
};
} // namespace A
int main() { return sizeof(A::P::B) + 34; }
