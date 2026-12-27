/* cf-test
purpose = "Normalize the concept passed through a pack expansion to an inner concept-id, including the empty conjunction."
clauses = ["temp.constr.normal", "temp.constr.fold", "temp.constr.order"]
mode = "run"
years = [26]
result = 42
*/
template<class T> concept Sized = sizeof(T) > 0;
template<class T> concept Small = Sized<T> && sizeof(T) <= 4;
template<class T, template<class> concept C> concept Test = C<T>;
template<class T, template<class> concept... Cs>
concept All = (Test<T, Cs> && ...);
template<class T> requires Sized<T> int f(T) { return 1; }
template<class T> requires All<T, Sized, Small> int f(T) { return 21; }
template<class T> requires (All<T> && Sized<T>) int g(T) { return 2; }
template<class T> requires Small<T> int g(T) { return 21; }
int main() { return f(0) + g(0); }
