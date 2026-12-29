/* cf-test
purpose = "Keep the layouts of unrelated enclosing specializations independent."
clauses = ["temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct X {
  struct S;
};
template<class T> struct X<T>::S {
  T n;
};
int main() {
  X<int>::S x{39};
  X<char>::S y{3};
  return x.n + y.n;
}
