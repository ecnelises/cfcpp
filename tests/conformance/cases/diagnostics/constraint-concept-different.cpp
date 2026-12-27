/* cf-test
purpose = "Textually identical expressions in different concepts stay distinct after forwarding a concept argument."
clauses = ["temp.constr.normal", "temp.constr.atomic", "temp.constr.order"]
mode = "diagnose"
years = [26]
code = "E.overload.ambiguous"
*/
template<class T> concept A = sizeof(T) > 0;
template<class T> concept B = sizeof(T) > 0;
template<class T, template<class> concept C> concept Apply = C<T>;
template<class T> requires Apply<T, A> int f(T);
template<class T> requires (Apply<T, B> && sizeof(T) < 8) int f(T);
int main() { return f(1); } // cf-fail
