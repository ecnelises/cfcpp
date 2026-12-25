/* cf-test
purpose = "A local derived class exposes an inherited protected field through a public using-declaration."
clauses = ["namespace.udecl", "class.access.spec"]
mode = "run"
result = 42
*/
struct Buffer {
protected:
    int n = 42;
};
template<class T> int value(T t) {
    struct Accessor : T {
        Accessor(T v) : T(v) {}
        using T::n;
    };
    return Accessor(t).n;
}
int main() { return value(Buffer{}); }
