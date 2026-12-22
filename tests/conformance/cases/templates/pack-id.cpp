/* cf-test
purpose = "A list expansion of a template-id inside a template argument list must not be parsed as a binary fold."
clauses = ["temp.variadic"]
mode = "constexpr"
*/
template<class T> struct Box {};
template<class... T> struct Many { static constexpr int count=sizeof...(T); };
template<class... T> using Wrap=Many<Box<T>...>;
static_assert(Wrap<>::count==0);
static_assert(Wrap<int,long,short>::count==3);
