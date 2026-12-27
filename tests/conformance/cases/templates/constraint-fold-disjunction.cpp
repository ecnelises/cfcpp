/* cf-test
purpose = "A unary disjunction of stronger constraints subsumes a binary disjunction with an initializer on the right."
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
template<class T> concept B = A<T> && sizeof(T) == 1;
template<class... T> requires (A<T> || ... || true)
constexpr int pick(T...) { return 1; }
template<class... U> requires (... || B<U>)
constexpr int pick(U...) { return 41; }
int main() {
  return pick(0, 'x') + pick(); // cf-fail
}
