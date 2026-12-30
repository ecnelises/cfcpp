/* cf-test
purpose = "Look up a member of the overload result chosen by an enum argument."
clauses = ["temp.arg.explicit", "temp.deduct.type"]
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
  template<E N, class T> static B<N, T> select(B<N, T> *);
  template<E N> static void select(...);
  template<E K> struct Find {
    using Result = decltype(select<K>(static_cast<Pack *>(nullptr)));
  };
};
using P = Pack<B<one, int>, B<two, long>>;
using X = P::Find<two>::Result::P;
static_assert(same<X, long>);
int main() { return 42; }
