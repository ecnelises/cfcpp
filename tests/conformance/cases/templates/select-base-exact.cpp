/* cf-test
purpose = "Keep direct deduction for a wide integer key."
clauses = ["temp.arg.explicit"]
mode = "run"
result = 42
*/
enum E : unsigned { one = 1, two = 2 };
template<unsigned long long I, class T> struct B {
  using P = T;
};
template<class X, class Y> constexpr bool same = false;
template<class T> constexpr bool same<T, T> = true;
template<unsigned long long N, class T> static B<N, T> select(B<N, T> *);
template<unsigned long long N> static void select(...);
static_assert(same<decltype(select<2>((B<2, long> *)nullptr)), B<2, long>>);
int main() { return 42; }
