/* cf-test
purpose = "Map the constrained second argument to the first parameter after reversal."
clauses = ["temp.func.order", "temp.constr.order", "over.match.oper"]
mode = "run"
result = 42
*/
template <class T>
concept Wide = sizeof(T) >= 2;
template <class T> struct Box {};
template <class T, Wide V> bool operator==(Box<T>, V) { return false; }
template <Wide A, Wide B> bool operator==(A, Box<B>) { return true; }
int main() { return Box<double>{} == 42 ? 42 : 1; }
