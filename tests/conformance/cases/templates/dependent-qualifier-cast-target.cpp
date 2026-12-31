/* cf-test
purpose = "Recognize a type-only cast context."
clauses = ["dcl.type.decltype", "temp.res"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) { return static_cast<decltype(t)::type>(42); }
int main() { return f(Box{}); }
