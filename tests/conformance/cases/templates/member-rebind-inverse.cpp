/* cf-test
purpose = "A parameter on an out-of-class definition does not share the spelling hidden by an inherited type in the declaration."
clauses = ["temp.local", "temp.mem", "class.member.lookup"]
mode = "run"
result = 42
*/
struct Base { using T = char; };
struct Pair { int a, b; };
template<class T> struct D : Base { int get(); };
template<class U> int D<U>::get() {
  U item{20, 22};
  return item.a + item.b;
}
int main() { D<Pair> item; return item.get(); }
