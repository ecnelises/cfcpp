/* cf-test
purpose = "Derive the nested class from the enclosing type parameter."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
struct B {
  int k = 42;
};
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S : T {};
int main() {
  X<B>::S s;
  return s.k;
}
