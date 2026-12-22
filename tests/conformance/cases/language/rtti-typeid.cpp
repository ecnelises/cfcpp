/* cf-test
purpose = "For a polymorphic glvalue typeid yields the dynamic type and discards top-level cv."
clauses = ["expr.typeid","type.info"]
mode = "run"
result = 42
*/
#include <typeinfo>
struct A { virtual ~A() = default; };
struct B : A {};
bool check(const A& a) { return typeid(a) == typeid(const B) && typeid(a) != typeid(A); }
int main() {
    B b;
    int n = 42;
    bool type_ok = typeid(++n) == typeid(int);
    return type_ok && check(b) ? n : 1;
}
