/* cf-test
purpose = "Exclude an explicit conversion template from an implicit call requirement."
clauses = ["over.match.funcs", "dcl.fct.spec", "class.conv.fct", "temp.constr.atomic"]
mode = "run"
result = 42
*/
struct Source;
template <class T> void take(T);
template <class T>
concept Allowed = requires(const Source &s) { take<T>(s); };
struct Source {
  template <class T>
    requires Allowed<T>
  explicit operator T() const {
    return 42;
  }
};
static_assert(!Allowed<int>);
int main() { return 42; }
