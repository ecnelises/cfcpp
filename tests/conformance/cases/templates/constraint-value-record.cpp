/* cf-test
purpose = "Match structural values projected from a named constant and a list with folded fields."
clauses = ["temp.constr.atomic", "temp.constr.order", "temp.type"]
mode = "run"
result = 42
*/
struct Key { int a; unsigned b; };
constexpr Key key{1,2};
template<class T, Key K> concept Good = sizeof(T) > 0 && K.b == 2;
template<class T> concept A = Good<T, Key{1, 1u+1u}> && true;
template<class T> requires Good<T, key> int pick(T) { return 0; }
template<class U> requires A<U> int pick(U) { return 42; }
int main() { return pick(0); }
