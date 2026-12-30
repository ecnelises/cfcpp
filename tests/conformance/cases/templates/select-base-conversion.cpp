/* cf-test
purpose = "Convert an explicitly supplied integer to the type of a single matching base argument."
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
template<int N, class T> static B<N, T> select(B<N, T> *);
template<int N> static void select(...);
struct D : B<2, long> {};
static_assert(same<decltype(select<2>((D *)nullptr)), B<2, long>>);
int main() { return 42; }
