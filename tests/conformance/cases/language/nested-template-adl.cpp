/* cf-test
purpose = "Find both ordinary and templated hidden friends of a nested specialization."
clauses = ["basic.lookup.argdep", "temp.friend", "class.nest"]
mode = "run"
result = 42
*/
namespace N {
struct Outer {
  template <class T> struct Inner {
    int value;
    friend int read(Inner a) { return a.value; }
    template <class U> friend int sum(Inner a, U b) { return a.value + b; }
  };
};
} // namespace N
int main() {
  N::Outer::Inner<int> a{20};
  return read(a) + sum(a, 2);
}
