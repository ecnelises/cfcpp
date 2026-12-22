/* cf-test
purpose = "An omitted nested argument matches only the substituted type and value defaults"
clauses = ["temp.param","temp.spec.partial.match"]
mode = "constexpr"
[cxx20]
clauses = ["temp.param", "temp.class.spec.match"]
*/
template <class T> struct Policy {};
template <class T, class U = Policy<T>, int N = sizeof(T)> struct Box {};
template <class T> struct Kind {
  static constexpr int id = 0;
};
template <class T> struct Kind<Box<T>> {
  static constexpr int id = 1;
};
static_assert(Kind<Box<int>>::id == 1);
static_assert(Kind<Box<int, Policy<int>, 4>>::id == 1);
static_assert(Kind<Box<int, Policy<char>>>::id == 0);
static_assert(Kind<Box<int, Policy<int>, 7>>::id == 0);
