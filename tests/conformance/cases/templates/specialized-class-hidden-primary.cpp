/* cf-test
purpose = "A later primary definition cannot overwrite a previously defined specialization."
clauses = ["temp.expl.spec", "temp.inst"]
mode = "run"
result = 42
*/
template<class T> struct Tag;
template<> struct Tag<int> { static int f(); };
template<class U> struct Tag { static int f() { return 1; } };
int Tag<int>::f() { return 41; }
int main() { return Tag<int>::f() + Tag<long>::f(); }
