/* cf-test
purpose = "Lookup a member overload from a nested class template."
clauses = ["temp.arg.explicit", "temp.deduct.call"]
mode = "run"
result = 42
*/
enum E : unsigned { one = 1, two = 2 };
template<int I, class T> struct B {
  using P = T;
};
template<class X, class Y> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
template<class... Types> struct Pack : Types... {
  template<int N, class T> static B<N, T> select(B<N, T> *);
  template<int N> static void select(...);
  template<int K> struct Find {
    using Result = decltype(select<K>(static_cast<Pack *>(nullptr)));
  };
};
using P = Pack<B<1, int>, B<2, long>>;
static_assert(same<P::Find<2>::Result, B<2, long>>);
int main() { return 42; }
