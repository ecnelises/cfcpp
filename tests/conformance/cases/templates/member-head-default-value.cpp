/* cf-test
purpose = "A default function argument retains its outer constant after renaming."
clauses = ["temp.mem", "dcl.fct.default"]
mode = "run"
result = 42
*/
template<int N> struct Box {
  template<class T> T get(T v = N);
};
template<int I> template<class U> U Box<I>::get(U v) { return v; }
int main() { return Box<42>{}.get<int>(); }
