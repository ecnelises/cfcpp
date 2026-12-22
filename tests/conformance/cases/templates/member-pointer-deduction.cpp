/* cf-test
purpose = "A single member pointer type pattern deduces the class and the type of the member, including a function type."
clauses = ["temp.deduct.type","temp.deduct.call"]
mode = "run"
result = 42
*/
struct X { int n; int get() const { return n; } };
template<class P> struct Info;
template<class M, class C> struct Info<M C::*> { using Owner = C; };
template<class M, class C> int read(const C& x, M C::*p) { return x.*p; }
int main() {
    using I = Info<decltype(&X::get)>;
    I::Owner x{42};
    return read(x, &X::n);
}
