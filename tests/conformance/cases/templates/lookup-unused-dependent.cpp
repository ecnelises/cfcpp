/* cf-test
purpose = "Keep dependent calls and parameter references valid without instantiating unavailable definitions"
clauses = ["temp.res", "temp.dep.candidate"]
mode = "run"
result = 42
*/
template<class T> int hidden(T x) { return fetch(x); }
template<class T> int ignored(T x) { return x; }
template<int N> int number() { return N; }
template<class T> int lazy() { return T::missing(); }
namespace N {
struct X { friend int fetch(X) { return 21; } };
}
int main() { return hidden(N::X{}) + ignored(10) + number<11>(); }
