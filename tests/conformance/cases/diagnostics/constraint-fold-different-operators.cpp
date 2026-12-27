/* cf-test
purpose = "Overlapping pack mappings do not make conjunction and disjunction folds comparable."
clauses = ["temp.constr.order", "temp.constr.normal"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> concept A = sizeof(T) > 0;
template<class T> concept B = A<T> && sizeof(T) < 8;
template<class... T> requires (A<T> || ...)
int pick(T...);
template<class... U> requires (true && ... && B<U>)
int pick(U...);
int main() {
  return pick(1, 2); // cf-fail
}
