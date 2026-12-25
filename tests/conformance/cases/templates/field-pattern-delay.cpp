/* cf-test
purpose = "Form pointers to class specializations without requiring their array elements or bounds to be valid yet."
clauses = ["temp.inst", "dcl.array"]
mode = "constexpr"
*/
template<class T, int N> struct Delayed { T data[N]; };
Delayed<void, 0> *p;
static_assert(sizeof(p) == sizeof(void*));
static_assert(sizeof(Delayed<int, 2>) == 2 * sizeof(int));
