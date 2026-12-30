/* cf-test
purpose = "Select the later member with the satisfied nonempty-pack constraint."
clauses = ["temp.variadic", "temp.constr"]
mode = "run"
result = 42
*/
template<class... U> struct Pack {
  static constexpr int n = sizeof...(U);
  using type = int;
};
template<class T, class... U> struct A {
  struct R {
    template<class... V> static int count(V...) { return sizeof...(V); }
    static int eval(int n)
      requires(sizeof...(U) > 0)
    {
      return n + sizeof...(U);
    }
    static int eval(int n)
      requires(sizeof...(U) == 0)
    {
      return n;
    }
  };
};
using X = A<char, short, int>;
int main() { return X::R::eval(40); }
