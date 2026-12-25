/* cf-test
purpose = "A direct bool conversion is well-formed while the same argument cannot be passed implicitly."
clauses = ["expr.prim.req", "dcl.init", "conv.bool"]
mode = "run"
result = 42
*/
void take(bool);
template<class T> concept Direct = requires(T t) { bool(t); bool{t}; };
template<class T> concept Copy = requires(T t) { take(t); };
template<Copy T> int test(T) { return 0; }
template<Direct T> int test(T) { return 42; }
static_assert(Copy<int> && !Copy<decltype(nullptr)>);
int main() { return test(nullptr); }
