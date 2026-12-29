/* cf-test
purpose = "Name an uninstantiated alias parameter through the enclosing namespace."
clauses = ["dcl.type.elab"]
mode = "run"
result = 42
*/
namespace L {
template<class T> struct A {
  using F = void (*)(class IO &, T &);
};
} // namespace L
L::IO *q;
int main() { return q ? 1 : 42; }
