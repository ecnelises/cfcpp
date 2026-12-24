/* cf-test
purpose = "Match requires clauses attached to nested template-heads."
clauses = ["temp.arg.template", "temp.constr.order"]
mode = "run"
result = 42
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <class T>
  requires C<T>
constexpr int n = 42;
template <template <class U>
            requires C<U>
          auto V>
int f() {
  return V<int>;
}
int main() { return f<n>(); }
