/* cf-test
purpose = "Explicitly specialize and instantiate a non-template member class of a class template."
clauses = ["temp.expl.spec", "temp.explicit", "temp.mem.class"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T> struct Outer {
  struct Inner {
    int get() const { return 2; }
  };
};
template <> struct Outer<int>::Inner {
  int get() const { return 40; }
};
template struct Outer<long>::Inner;
int main() {
  Outer<int>::Inner a;
  Outer<long>::Inner b;
  return a.get() + b.get();
}
