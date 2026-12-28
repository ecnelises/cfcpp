/* cf-test
purpose = "Use positions for both renamed outer parameters and inner template parameter lists in class declarations."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "run"
result = 42
*/
template<class T> requires (sizeof(T) >= 2) struct Cell;
template<class X> requires (sizeof(X) >= 2) struct Cell { X x; };
template<class T, template<class U, T> class F> struct Decl;
template<class X, template<class V, X> class G> struct Decl {};
int main() { Cell<int> c{42}; return c.x; }
