/* cf-test
purpose = "Only C++26 expands corresponding logical folds for constraint subsumption"
clauses = ["temp.constr.order","temp.constr.normal"]
mode = "diagnose"
[cxx20]
code = "E.overload.ambiguous"
[cxx23]
code = "E.overload.ambiguous"
[cxx26]
mode = "run"
result = 42
clauses = ["temp.constr.order","temp.constr.normal","temp.constr.fold"]
*/
template <class T>
concept A = true;
template <class T>
concept B = A<T> && true;
template <class... U>
  requires(A<U> && ...)
int f(U...) {
  return 1;
}
template <class... V>
  requires(B<V> && ...)
int f(V...) {
  return 42;
}
int main() {
  return f(2, 3); // cf-fail
}
