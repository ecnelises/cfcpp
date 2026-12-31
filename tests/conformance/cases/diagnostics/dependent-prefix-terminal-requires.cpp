/* cf-test
purpose = "A terminal class or alias template name in a requirement parameter can omit the template keyword from C++23."
clauses = ["temp.names", "temp.res"]
mode = "diagnose"
[cxx20]
code = "E.template.prefix"
[cxx23]
mode = "run"
result = 42
[cxx26]
mode = "run"
result = 42
*/
struct Val {
  int x = 42;
};
struct X {
  using type = Val;
  template<class T> struct R : Val {
    using type = Val;
  };
  template<class T> using A = Val;
};
template<class T>
concept C = requires(T::A<int> v) { v.x; }; // cf-fail
int main() { return C<X> ? 42 : 1; }
