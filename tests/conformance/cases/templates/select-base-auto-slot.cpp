/* cf-test
purpose = "Keep the type of an enumeration for a base with an auto non-type parameter."
clauses = ["temp.arg.explicit", "temp.arg.nontype"]
mode = "run"
result = 42
*/
enum E : unsigned { one = 1, two = 2 };
template<auto I, class T> struct B {
  using P = T;
};
template<class X, class Y> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
template<class... Types> struct Pack : Types... {
  template<E N, class T> static B<N, T> select(B<N, T> *);
  template<E N> static void select(...);
  template<E K> struct Find {
    using Result = decltype(select<K>(static_cast<Pack *>(nullptr)));
  };
};
using P = Pack<B<one, int>, B<two, long>>;
static_assert(same<P::Find<two>::Result, B<two, long>>);
int main() { return 42; }
