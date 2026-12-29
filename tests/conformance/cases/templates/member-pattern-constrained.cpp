/* cf-test
purpose = "Match the associated constraint of the enclosing template."
clauses = ["temp.mem.class", "temp.constr"]
mode = "run"
result = 42
*/
template<class T>
  requires(sizeof(T) > 1)
struct X {
  struct S;
};
template<class T>
  requires(sizeof(T) > 1)
struct X<T>::S {
  T n;
};
int main() {
  X<int>::S s{42};
  return s.n;
}
