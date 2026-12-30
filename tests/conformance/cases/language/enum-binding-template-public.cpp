/* cf-test
purpose = "Resolve a public enumerator with a dependent initializer."
clauses = ["class.access", "temp.inst"]
mode = "run"
result = 42
*/
template<int K> struct A {
  enum E { v = K };
};
using X = A<42>;
int main() { return X::v; }
