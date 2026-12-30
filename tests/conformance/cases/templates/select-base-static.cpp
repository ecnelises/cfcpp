/* cf-test
purpose = "Call a static function template on the enclosing pack specialization."
clauses = ["temp.arg.explicit", "temp.deduct.call"]
mode = "run"
result = 42
*/
enum E : unsigned { one = 1, two = 2 };
template<E I, class T> struct B {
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
static_assert(same<decltype(P::select<two>((P *)nullptr)), B<two, long>>);
int main() { return 42; }
