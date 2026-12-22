/* cf-test
purpose = "The same argument pack is deduced consistently from a member function signature and the explicit arguments."
clauses = ["temp.deduct.type","temp.deduct.call","temp.variadic"]
mode = "run"
result = 42
*/
struct Box {
    int n;
    int add(int a, long b) const { return n + a + b; }
};
template<class R, class T, class... A>
R call(const T& t, R (T::*f)(A...) const, A... args) {
    return (t.*f)(args...);
}
int main() {
    Box x{20};
    return call(x, &Box::add, 10, 12L);
}
