/* cf-test
purpose = "Out-of-class definition of a member type keeps it available through a substituted qualifier."
clauses = ["temp.inst", "basic.lookup.qual"]
mode = "run"
result = 42
*/
template<class T> struct Tag { using value = typename T::Inner; };
struct A { struct Inner; };
struct A::Inner { int n = 42; };
int main() { return Tag<A>::value{}.n; }
