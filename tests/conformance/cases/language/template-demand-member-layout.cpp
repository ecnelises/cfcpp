/* cf-test
purpose = "A data member declaration instantiates its non-reference class type."
clauses = ["temp.inst"]
mode = "run"
result = 42
*/
template <class T> struct X {
  T a;
};
struct S {
  X<int> x;
};
int main() {
  S s{{42}};
  return s.x.a;
}
