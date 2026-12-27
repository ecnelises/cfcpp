/* cf-test
purpose = "Expand concrete concept arguments into conjunctions and disjunctions, retaining the binary initializer and forwarding a pack."
clauses = ["temp.constr.normal", "temp.constr.order", "temp.constr.fold", "temp.variadic"]
mode = "run"
years = [26]
result = 42
*/
template<class T> concept Sized = sizeof(T) > 0;
template<class T> concept Four = sizeof(T) == 4;
template<class T, template<class> concept... Cs> concept All = (Cs<T> && ...);
template<class T, template<class> concept... Ds> concept Forward = All<T, Ds...>;
template<class T, template<class> concept... Cs> concept Any = (... || Cs<T>);
template<class T, template<class> concept... Cs> concept WithSize = (Sized<T> && ... && Cs<T>);
template<class T> requires Four<T> int a(T) { return 1; }
template<class T> requires Forward<T, Sized, Four> int a(T) { return 14; }
template<class T> requires Any<T, Sized, Four> int b(T) { return 2; }
template<class T> requires Four<T> int b(T) { return 14; }
template<class T> requires Four<T> int c(T) { return 3; }
template<class T> requires WithSize<T, Four> int c(T) { return 14; }
int main() { return a(0) + b(0) + c(0); }
