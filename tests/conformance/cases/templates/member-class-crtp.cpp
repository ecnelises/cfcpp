/* cf-test
purpose = "Defer the base of a nested cursor until its enclosing view is complete."
clauses = ["temp.inst", "temp.mem.class"]
mode = "run"
result = 42
*/
template<class T> struct Facade { struct Cursor : T { int answer() { return 42; } }; };
struct View : Facade<View> {};
int main() { return View::Cursor{}.answer(); }
