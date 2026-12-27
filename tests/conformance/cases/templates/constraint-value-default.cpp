/* cf-test
purpose = "Compose a converted argument with an arithmetic default that uses a preceding parameter."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
template<class T, long A, long B = A + 1> concept Span = sizeof(T) > 0 && A < B;
template<class T, int X> concept Step = Span<T, X + 1> && true;
template<class T> requires Span<T, 2, 3> int pick(T) { return 0; }
template<class U> requires Step<U, 1> int pick(U) { return 42; }
int main() { return pick(0); }
