/* cf-test
purpose = "A requirement can probe a dependent static function with a local argument."
clauses = ["temp.res", "expr.prim.req"]
mode = "run"
result = 42
*/
template<class T> struct Traits {};
template<class T> int f(T p) {
  if constexpr (requires { Traits<T>::go(p); })
    return Traits<T>::go(p);
  else
    return p;
}
int main() { return f(42); }
