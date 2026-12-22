/* cf-test
purpose = "Pointer and pointer-to-const partial specializations are selected over the primary template."
clauses = ["temp.class.spec.match"]
mode = "constexpr"
[cxx23]
clauses = ["temp.spec.partial.match"]
[cxx26]
clauses = ["temp.spec.partial.match"]
*/
template<class T> struct Rank { static constexpr int value = 0; };
template<class T> struct Rank<T*> { static constexpr int value = 1; };
template<class T> struct Rank<const T*> { static constexpr int value = 2; };
template<> struct Rank<int*> { static constexpr int value = 3; };
static_assert(Rank<int>::value == 0);
static_assert(Rank<double*>::value == 1);
static_assert(Rank<const int*>::value == 2);
static_assert(Rank<int*>::value == 3);
