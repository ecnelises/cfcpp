/* cf-test
purpose = "Convert a dependent enumeration key to the fixed slot type in a variadic hierarchy."
clauses = ["temp.arg.explicit", "temp.deduct.call", "temp.variadic"]
mode = "run"
result = 42
*/
enum E : unsigned { one = 1, two = 2 };
template<unsigned long long I, class T> struct B {
  using P = T;
};
template<class X, class Y> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
template<class Key, class... Types> struct Pack : Types... {
  template<Key N, class T> static B<N, T> select(B<N, T> *);
  template<Key N> static void select(...);
  template<Key K> struct Find {
    using Result = decltype(select<K>(static_cast<Pack *>(nullptr)));
  };
};
using P = Pack<E, B<one, int>, B<two, long>>;
static_assert(same<P::Find<two>::Result, B<two, long>>);
int main() { return 42; }
