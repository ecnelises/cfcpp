/* cf-test
purpose = "A binary conjunction folds its pack pattern and retains the separate initializer constraint in C++26."
clauses = ["temp.constr.order", "temp.constr.normal"]
mode = "diagnose"
[cxx20]
code = "E.overload.ambiguous"
[cxx23]
code = "E.overload.ambiguous"
[cxx26]
mode = "run"
result = 42
clauses = ["temp.constr.order", "temp.constr.normal", "temp.constr.fold"]
*/
template<class T> concept A = sizeof(T) > 0;
template<class T> concept B = A<T> && sizeof(T) <= 8;
template<class... T> requires (A<T> && ...)
constexpr int pick(T...) { return 1; }
template<class... U> requires ((sizeof...(U) < 3) && ... && B<U>)
constexpr int pick(U...) { return 21; }
int main() {
  return pick(1, 2) + pick() + pick(1, 2, 3) - 1; // cf-fail
}
