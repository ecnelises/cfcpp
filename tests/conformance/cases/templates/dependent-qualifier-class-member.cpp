/* cf-test
purpose = "Recognize a type-only member declaration context."
clauses = ["dcl.type.decltype", "temp.res"]
mode = "run"
result = 42
*/
struct Box {
  using type = int;
  template<class U> using Rebind = U;
};
template<class T> int f(T t) {
  struct P {
    decltype(t)::type n;
  };
  return P{42}.n;
}
int main() { return f(Box{}); }
