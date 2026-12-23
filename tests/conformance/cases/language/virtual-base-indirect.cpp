/* cf-test
purpose = "A reference to an intermediate base reaches the outer shared storage."
clauses = ["class.mi","conv.ptr"]
mode = "run"
result = 42
*/
struct Base {
  int k = 41;
};
struct A : virtual Base {};
struct B : A {};
int read(A &a) { return a.k + 1; }
int main() {
  B b;
  return read(b);
}
