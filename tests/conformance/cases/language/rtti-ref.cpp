/* cf-test
purpose = "A successful dynamic reference cast preserves object identity."
clauses = ["expr.dynamic.cast"]
mode = "run"
result = 42
*/
struct A { virtual ~A() = default; };
struct B : A { int x = 1; };
void set(A& p) { dynamic_cast<B&>(p).x = 42; }
int main() { B b; set(b); return b.x; }
