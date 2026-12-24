/* cf-test
purpose = "Omit an explicit true constructor from an implicit call requirement."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.ctor", "temp.constr.atomic"]
mode = "run"
result = 42
*/
struct C;
void take(C);
template <class T>
concept Allowed = requires(T t) { take(t); };
struct C {
  template <class T>
    requires Allowed<T>
  explicit(true) C(T) {}
};
static_assert(!Allowed<int>);
int main() { return 42; }
