/* cf-test
purpose = "Explicitly specialize a member class template of a class template using two heads and define its member out of class."
clauses = ["temp.expl.spec", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct Outer {
  template <class U> struct Inner {
    int get() const { return 1; }
  };
};
template <> template <> struct Outer<int>::Inner<long> {
  int get() const;
};
int Outer<int>::Inner<long>::get() const { return 40; }
int main() {
  return Outer<int>::Inner<long>{}.get() + Outer<int>::Inner<int>{}.get() +
         Outer<long>::Inner<long>{}.get();
}
