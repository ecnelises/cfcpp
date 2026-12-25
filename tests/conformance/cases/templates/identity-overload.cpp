/* cf-test
purpose = "Two function templates with the same instantiation arguments and types retain distinct overload identities"
clauses = ["temp.over.link", "temp.constr.order"]
mode = "run"
result = 42
*/
#define OVERLOADS \
template<class T> int get(T x) { return 0; } \
template<class T> int get(T x) requires (sizeof(T) > 1) {return 42;}
OVERLOADS
int main(){return get(0) + get('0');}
