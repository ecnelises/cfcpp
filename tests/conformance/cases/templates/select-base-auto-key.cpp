/* cf-test
purpose = "Substitute an auto non-type parameter before matching the fixed base key."
clauses = ["temp.arg.explicit", "temp.arg.nontype"]
mode = "run"
result = 42
*/
enum E : unsigned { one = 1, two = 2 };
template<unsigned long long I, class T> struct B {
  using P = T;
};
template<class X, class Y> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
template<class... Types> struct Pack : Types... {
  template<auto N, class T> static B<N, T> select(B<N, T> *);
  template<auto N> static void select(...);
  template<auto K> struct Find {
    using Result = decltype(select<K>(static_cast<Pack *>(nullptr)));
  };
};
using P = Pack<B<one, int>, B<two, long>>;
static_assert(same<P::Find<two>::Result, B<two, long>>);
int main() { return 42; }
