/* cf-test
purpose = "Expanding aliases does not identify two different template parameters merely because deduction found the same concrete type."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.alias"]
mode = "diagnose"
code = "E.overload.ambiguous"
*/
template<class T> using Id = T;
template<class T> concept Sized = sizeof(T) > 0;
template<class T, class U> requires Sized<T>
int f(T, U) { return 1; }
template<class X, class Y> requires (Sized<Id<Y>> && true)
int f(X, Y) { return 2; }
int main() { return f(0, 0); } // cf-fail
