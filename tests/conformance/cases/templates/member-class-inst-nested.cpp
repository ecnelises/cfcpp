/* cf-test
purpose = "Explicitly instantiate nested member class templates, including defaulted template arguments and extern template declarations."
clauses = ["temp.explicit", "temp.param", "temp.mem"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
template <class T = int> struct Outer {
  template <class U = T> struct Inner {
    int value() const { return int(sizeof(T) + sizeof(U)); }
  };
};
template struct Outer<int>::Inner<long>;
template struct Outer<>::Inner<>;
extern template struct Outer<short>::Inner<short>;
int main() {
  Outer<int>::Inner<long> a;
  Outer<>::Inner<> b;
  return a.value() + b.value() + 42 - int(sizeof(int) + sizeof(long)) -
         int(sizeof(int) + sizeof(int));
}
